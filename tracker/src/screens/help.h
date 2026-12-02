#ifndef __HELP_H__
#define __HELP_H__

#include "chipnomad_lib.h"
#include "gfx.h"

const char* helpFXHint(chipnomad::Project& p, uint8_t* fx, bool isTable, uint8_t instrumentIdx);
const char* helpFXDescription(chipnomad::Project& p, chipnomad::FX fxIdx, uint8_t instrumentIdx);
void drawFXHelp(Gfx& gfx, chipnomad::Project& p, chipnomad::FX fxIdx, uint8_t instrumentIdx);

#endif // __HELP_H__