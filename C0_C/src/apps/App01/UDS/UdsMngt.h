//**************************************************************************************************
//! @file UdsMngt.h
//! @brief App01 BRBL and UDS lifecycle.
//! @version 1.0.0
//**************************************************************************************************
#ifndef BMS_MULTIC_UDS_MNGT_H
#define BMS_MULTIC_UDS_MNGT_H
#include <ItfTypes.h>
//! @brief Register App01 UDS callbacks in AppInit and validate BRBL on target.
//! @details DDI and local Dataset release DIDs have independent availability.
//!          Hardware SecurityAccess stays denied until the complete setup succeeds.
//!          Native AUTO_SA with Shutdown is enabled only after all checks pass.
//!          Clears the $11 $03 request kept across the App01 MATCH soft reset.
//! @pre MATCH communication is initialized. Called by the owning App01 task.
extern TVoid vUdsMngtInit(TVoid);
//! @brief Indique que le BRBL et la configuration UDS sont prets selon le controle BMS_M.
//! @retval TRUE Validation, cles et configuration completes sur cible.
//! @retval FALSE Controle non termine ou en echec.
//! @note En simulation, le resultat de registration UDS represente la condition BRBL.
extern TBoolean boUdsMngtBrblReady(TVoid);
//! @brief Indique que le dernier service traite en Run est un $11 $03 accepte.
//! @retval TRUE PtcUds repond $51 $03 puis arrete App01 : App02 doit redemarrer aussi.
//! @retval FALSE Aucun $11 $03 accepte, refus NRC, autre service, ou profil PC.
//! @note Conserve pendant le Shutdown d'App01 et efface par vUdsMngtInit.
extern TBoolean boUdsMngtWarmResetRequested(TVoid);
//! @brief Publish BRBL diagnostics and DTC inputs in AppRun on the target.
//! @pre AppInit ran in the owning App01 task.
extern TVoid vUdsMngtRun(TVoid);
//! @brief Revoke hardware UDS readiness and clear private key storage in AppShutdown.
extern TVoid vUdsMngtShutdown(TVoid);
#endif
