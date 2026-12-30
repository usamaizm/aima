/*
 * Regression check: every header below must be self-contained (usable
 * without including anything else first) and safe to include twice.
 * This file is only syntax-checked by `make test`; it is not linked
 * into the aima executable.
 *
 * agi.h is intentionally not included here: its legacy prototypes for
 * analyze_data/make_decision conflict with reasoning.h, so the two
 * cannot appear in one translation unit until that API duplication is
 * resolved. agi.h alone is self-contained.
 */
#include "audio.h"
#include "io.h"
#include "knowledge.h"
#include "language.h"
#include "learning.h"
#include "main.h"
#include "reasoning.h"
#include "vision.h"

#include "audio.h"
#include "io.h"
#include "knowledge.h"
#include "language.h"
#include "learning.h"
#include "main.h"
#include "reasoning.h"
#include "vision.h"
