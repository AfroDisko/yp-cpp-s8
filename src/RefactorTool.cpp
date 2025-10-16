#include "clang/ASTMatchers/ASTMatchFinder.h"
#include "clang/ASTMatchers/ASTMatchers.h"
#include "clang/Rewrite/Core/Rewriter.h"
#include "clang/Tooling/CommonOptionsParser.h"
#include "clang/Tooling/Refactoring.h"
#include "clang/Tooling/Tooling.h"
#include "llvm/Support/CommandLine.h"

#include <clang/AST/Decl.h>
#include <clang/AST/DeclCXX.h>
#include <clang/AST/Type.h>
#include <clang/Basic/DiagnosticOptions.h>
#include <clang/Basic/LangOptions.h>
#include <clang/Basic/SourceLocation.h>
#include <clang/Basic/TypeTraits.h>
#include <clang/Frontend/TextDiagnosticPrinter.h>
#include <clang/Lex/Lexer.h>
#include <llvm-20/llvm/Support/Debug.h>
#include <llvm-20/llvm/Support/FileSystem.h>
#include <llvm-20/llvm/Support/raw_ostream.h>
#include <memory>
#include <system_error>
#include <utility>

#include "RefactorTool.h"

using namespace clang;
using namespace clang::ast_matchers;
using namespace clang::tooling;

static llvm::cl::OptionCategory ToolCategory("refactor-tool options");

void RefactorHandler::run(const MatchFinder::MatchResult &Result) {
    auto &Diag = Result.Context->getDiagnostics();
    auto &SM = *Result.SourceManager;

    if (const auto *Dtor = Result.Nodes.getNodeAs<CXXDestructorDecl>("nvDtor")) {
        handle_nv_dtor(Dtor, Diag, SM);
    }

    if (const auto *Method = Result.Nodes.getNodeAs<CXXMethodDecl>("noOverride");
        Method && Method->size_overridden_methods() > 0 && !Method->hasAttr<OverrideAttr>()) {
        handle_miss_override(Result, Method, Diag, SM);
    }

    if (const auto *LoopVar = Result.Nodes.getNodeAs<VarDecl>("nonRefConstVar")) {
        handle_crange_for(Result, LoopVar, Diag, SM);
    }
}

void RefactorHandler::handle_nv_dtor(const CXXDestructorDecl *Dtor, DiagnosticsEngine &Diag, SourceManager &SM) {
    if (SM.getMainFileID() != SM.getFileID(Dtor->getLocation())) {
        return;
    }

    SourceLocation loc = Dtor->getLocation();
    if (!Rewrite.InsertTextBefore(loc, "virtual ")) {
        virtualDtorLocations.insert(loc.getHashValue());
    }

    const unsigned DiagID = Diag.getCustomDiagID(DiagnosticsEngine::Remark, "destructor virtualized");
    Diag.Report(loc, DiagID);
}

void RefactorHandler::handle_miss_override(const MatchFinder::MatchResult &result, const CXXMethodDecl *Method,
                                           DiagnosticsEngine &Diag, SourceManager &SM) {
    if (SM.getMainFileID() != SM.getFileID(Method->getLocation())) {
        return;
    }

    const LangOptions &langOpts = result.Context->getLangOpts();

    if (Method->hasBody()) {
        Rewrite.InsertText(Lexer::GetBeginningOfToken(Method->getBody()->getBeginLoc(), SM, langOpts), "override ",
                           false);
    } else {
        Rewrite.InsertText(Lexer::getLocForEndOfToken(Method->getEndLoc(), 0, SM, langOpts), " override");
    }

    const unsigned DiagID = Diag.getCustomDiagID(DiagnosticsEngine::Remark, "override added");
    Diag.Report(Method->getLocation(), DiagID);
}

void RefactorHandler::handle_crange_for(const MatchFinder::MatchResult &result, const VarDecl *LoopVar,
                                        DiagnosticsEngine &Diag, SourceManager &SM) {
    const LangOptions &langOpts = result.Context->getLangOpts();

    Rewrite.InsertText(
        Lexer::getLocForEndOfToken(LoopVar->getTypeSourceInfo()->getTypeLoc().getEndLoc(), 0, SM, langOpts), "&");

    const unsigned DiagID = Diag.getCustomDiagID(DiagnosticsEngine::Remark, "variable const-referenced");
    Diag.Report(LoopVar->getLocation(), DiagID);
}

auto NvDtorMatcher() {
    return cxxDestructorDecl(ofClass(isDerivedFrom(
        cxxRecordDecl(has(cxxDestructorDecl(unless(isImplicit()), unless(isVirtualAsWritten())).bind("nvDtor"))))));
}

auto NoOverrideMatcher() { return cxxMethodDecl(isOverride(), unless(cxxDestructorDecl())).bind("noOverride"); }

auto NoRefConstVarInRangeLoopMatcher() {
    return cxxForRangeStmt(
        hasLoopVariable(varDecl(hasType(qualType(isConstQualified(), unless(referenceType()), unless(builtinType()))))
                            .bind("nonRefConstVar")));
}

ComplexConsumer::ComplexConsumer(Rewriter &Rewrite) : Handler(Rewrite) {
    Finder.addMatcher(NvDtorMatcher(), &Handler);
    Finder.addMatcher(NoOverrideMatcher(), &Handler);
    Finder.addMatcher(NoRefConstVarInRangeLoopMatcher(), &Handler);
}

void ComplexConsumer::HandleTranslationUnit(ASTContext &Context) { Finder.matchAST(Context); }

std::unique_ptr<ASTConsumer> CodeRefactorAction::CreateASTConsumer(CompilerInstance &CI, StringRef file) {
    RewriterForCodeRefactor.setSourceMgr(CI.getSourceManager(), CI.getLangOpts());
    return std::make_unique<ComplexConsumer>(RewriterForCodeRefactor);
}

bool CodeRefactorAction::BeginSourceFileAction(CompilerInstance &CI) {
    RewriterForCodeRefactor.setSourceMgr(CI.getSourceManager(), CI.getLangOpts());
    return true;
}

void CodeRefactorAction::EndSourceFileAction() {
    if (RewriterForCodeRefactor.overwriteChangedFiles()) {
        llvm::errs() << "Error applying changes to files.\n";
    }
}

int main(int argc, const char **argv) {
    auto ExpectedParser = CommonOptionsParser::create(argc, argv, ToolCategory);
    if (!ExpectedParser) {
        llvm::errs() << ExpectedParser.takeError();
        return 1;
    }
    CommonOptionsParser &OptionsParser = ExpectedParser.get();

    ClangTool Tool(OptionsParser.getCompilations(), OptionsParser.getSourcePathList());

    return Tool.run(newFrontendActionFactory<CodeRefactorAction>().get());
}
