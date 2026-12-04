# Nettoyage additionnel propre a l'integration VS Code.
# Le clean fournisseur reste un prerequis et ses Makefiles ne sont pas modifies.

VSCODE_ANALYSIS_REPORT ?= $(ROOT_PATH)/_debug/analysis/PC-lint.txt

.PHONY: vscode-clean
vscode-clean: clean
	@powershell.exe -NoProfile -ExecutionPolicy Bypass -Command "if (Test-Path -LiteralPath '$(VSCODE_ANALYSIS_REPORT)' -ErrorAction Stop) { Remove-Item -LiteralPath '$(VSCODE_ANALYSIS_REPORT)' -Force -ErrorAction Stop }"
