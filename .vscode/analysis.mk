# Exporte le profil choisi sans compiler ni regenerer les sources.
# Charger apres le Makefile natif. La recette C du profil PC lit CFLAGS.
# Les lignes MATCH_* sont lues par Match-Profile.ps1 et Test-Toolchain.py.
.PHONY: vscode-analysis
vscode-analysis:
	$(info MATCH_INCLUDES=$(CC_INCLUDES) $(SUB_CC_INCLUDES_ITF) $(SUB_CC_INCLUDES_GLOBAL) $(SUB_CC_INCLUDES_SYSTEM) $(foreach app,$(APP_DIRS),$(SUB_CC_INCLUDES_APP_$(app))))
	$(info MATCH_FLAGS=$(if $(filter %main_cen_ttc2xxx_pc.mk,$(MAKEFILE_LIST)),$(CFLAGS),$(CC_FLAGS) $(C_FLAGS) $(C_FLAGS_ADD) $(C_OPTS)))
	$(info MATCH_LINT_RULE=$(LINT_RULE))
	$(info MATCH_LINT_PROGRAM=$(LINT_PROGRAM))
	$(info MATCH_LINT_PLUS=$(LINT_PLUS))
	$(info MATCH_COMPILER=$(CC))
	$(info MATCH_SOURCES=$(SUB_LINT))
# La commande echo donne une recette explicite a cette cible de lecture seule.
	@echo MATCH_ANALYSIS_READY

# Reprendre les appels du bloc LINT_CHECK des Makefiles MATCH MultiC.
# Leurs macros conservent les includes et sources propres a chaque application.
.PHONY: vscode-lint
vscode-lint:
	$(foreach app,$(APP_DIRS),	$(call lint_app,$(app)))
	$(call lint_core)
