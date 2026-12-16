//**************************************************************************************************
//! @file DatasetProject.h
//! @brief App01 integration settings and aliases for this project's generated MATCH diagnostics.
//**************************************************************************************************
#ifndef DATASET_PROJECT_H
#define DATASET_PROJECT_H

//! Apply the existing BRBL gate before reading flash and authorizing the Dataset pair.
#define DATASET_REQUIRES_BRBL 0
//! Preserve the project's local compatibility DTC when peer authorization is lost.
#define DATASET_REPORT_PEER_LOSS_AS_COMPAT 0

#endif /* DATASET_PROJECT_H */
