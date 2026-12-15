#ifndef EFFECT_LIB_ROT_H
#define EFFECT_LIB_ROT_H

#include "effect.h"

/**
 * @file rot.h
 * @brief Rotation matrices built from an angle.
 */

/** @brief Build the rotation of @p angle about X in @p m. */
void effectMatrixSetRotX(s16 angle, MATRIX *m);

/** @brief Build the rotation of @p angle about Y in @p m. */
void effectMatrixSetRotY(s16 angle, MATRIX *m);

/** @brief Build the rotation of @p angle about Z in @p m. */
void effectMatrixSetRotZ(s16 angle, MATRIX *m);

/** @brief Build the Z, X then Y rotation of @p angles in @p out. */
void effectMatrixSetRotZXY(SVECTOR *angles, MATRIX *out);

#endif /* EFFECT_LIB_ROT_H */
