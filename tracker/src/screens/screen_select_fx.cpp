#include "screen_select_fx.h"
#include "help.h"

void ScreenSelectFX::setup(const ScreenData& input) {
  instrumentIdx = input.instrumentIdx;
  chipnomad::InstrumentType type = (instrumentIdx != EMPTY_VALUE_8 && instrumentIdx < PROJECT_MAX_INSTRUMENTS) ?
    state.project->instruments[instrumentIdx].type : chipnomad::InstrumentType::none;

  // Setup FX list
  rowGroups.clear();
  columnCounts.clear();
  groupStartRows.clear();
  groupToFXGroups.clear();

  fillGroupMapping(0); // Sequencer FX
  fillGroupMapping(1); // Modulation FX
  if (type != chipnomad::InstrumentType::none) {
    fillGroupMapping(1 + static_cast<int>(type)); // Instrument-specific FX
  }

  // Find the FX from the input in the groups
  cursorRow = 0;
  cursorCol = 0;
  for (int c = 0; c < groupToFXGroups.size(); c++) {
    chipnomad::FXGroup& fxGroup = chipnomad::fxGroups[groupToFXGroups[c]];
    for (int d = 0; d < fxGroup.count; d++) {
      if (fxGroup.fxList[d].fx == input.intValue) {
        cursorRow = groupStartRows[c] + (d / fxGroup.columns);
        cursorCol = d % fxGroup.columns;
        break;
      }
    }
  }
}

void ScreenSelectFX::fillGroupMapping(int fxGroupIdx) {
  chipnomad::FXGroup& fxGroup = chipnomad::fxGroups[fxGroupIdx];
  int columns = fxGroup.columns;
  int rows = (fxGroup.count + fxGroup.columns - 1) / columns;
  int lastRowColumns = fxGroup.count % columns;
  if (lastRowColumns == 0) lastRowColumns = columns;
  int groupIdx = groupStartRows.size();
  groupStartRows.push_back(rowGroups.size());
  for (int c = 0; c < rows; c++) {
    rowGroups.push_back(groupIdx);
    columnCounts.push_back(c == rows - 1 ? lastRowColumns : columns);
  }
  groupToFXGroups.push_back(fxGroupIdx);
}

void ScreenSelectFX::drawStatic() {
  gfx.setFgColor(gfx.theme.selection);
  gfx.print(0, 0, "SELECT FX");
}

int ScreenSelectFX::getGroupY(int group) {
  int y = 7; // Start below help text
  int currentGroup = rowGroups[cursorRow];

  for (int c = 0; c < group; c++) {
    if (c != currentGroup) {
      y += 2;
    } else {
      y += (groupStartRows[c + 1] - groupStartRows[c]) + 2;
    }
  }
  return y;
}

void ScreenSelectFX::drawCursor(int col, int row) {
  int group = rowGroups[row];
  gfx.cursor(col * 4, getGroupY(group) + row - groupStartRows[group] + 1, 3);
}

void ScreenSelectFX::drawRowHeader(int row, CellState cellState) {
  int group = rowGroups[row];
  if (group == rowGroups[cursorRow]) {
    gfx.setFgColor(gfx.theme.textValue);
  } else {
    gfx.setFgColor(gfx.theme.textTitles);
  }
  gfx.print(0, getGroupY(group), chipnomad::fxGroups[groupToFXGroups[group]].name);
}

void ScreenSelectFX::drawCell(int col, int row, CellState cellState) {
  int group = rowGroups[row];
  if (group != rowGroups[cursorRow]) return; // Only draw cells in the current group, skip others

  chipnomad::FXGroup& fxGroup = chipnomad::fxGroups[groupToFXGroups[group]];
  int rowInGroup = row - groupStartRows[group];
  int fxIdx = rowInGroup * fxGroup.columns + col;

  gfx.setFgColor(cellState == CellState::focus ? gfx.theme.textValue : gfx.theme.textDefault);
  gfx.print(col * 4, getGroupY(group) + 1 + rowInGroup, fxGroup.fxList[fxIdx].name);

  if (col == cursorCol && row == cursorRow) drawFXHelp(gfx, *state.project, fxGroup.fxList[fxIdx].fx, instrumentIdx);
}

bool ScreenSelectFX::onEvent(const Event& e) {
  if (e.type != EventType::input) return false;

  int group = rowGroups[cursorRow];

  if (e.keys == 0) {
    // Selection complete
    chipnomad::FXGroup& fxGroup = chipnomad::fxGroups[groupToFXGroups[group]];
    int rowInGroup = cursorRow - groupStartRows[group];
    int fxIdx = rowInGroup * fxGroup.columns + cursorCol;
    events.dispatch(Event::popScreen(ScreenEnum::selectFX, ScreenData::selectFXOutput(fxGroup.fxList[fxIdx].fx)));
    return true;
  }

  if (e.keys & keyEdit) {
    int oldCursorRow = cursorRow;
    int oldCursorCol = cursorCol;

    if (e.keys & keyRight) {
      // Move to next FX
      cursorCol++;
      if (cursorCol == getColumnCount(cursorRow) ) {
        cursorCol = 0;
        cursorRow++;
        if (cursorRow == getRowCount()) {
          cursorRow--;
          cursorCol = getColumnCount(cursorRow) - 1;
        }
      }
    } else if (e.keys & keyLeft) {
      // Move to previous FX
      cursorCol--;
      if (cursorCol < 0) {
        cursorRow--;
        if (cursorRow < 0) {
          cursorRow++;
          cursorCol = 0;
        } else {
          cursorCol = getColumnCount(cursorRow) - 1;
        }
      }
    } else if (e.keys & keyUp) {
      // Move up one row
      if (cursorRow > 0) {
        cursorRow--;
        if (cursorCol >= getColumnCount(cursorRow)) {
          cursorCol = getColumnCount(cursorRow) - 1;
        }
      }
    } else if (e.keys & keyDown) {
      // Move down one row
      if (cursorRow < getRowCount()) {
        cursorRow++;
        if (cursorCol >= getColumnCount(cursorRow)) {
          cursorCol = getColumnCount(cursorRow) - 1;
        }
      }
    }

    if (oldCursorCol != cursorCol || oldCursorRow != cursorRow) {
      // Cursor moved, update the screen
      if (rowGroups[cursorRow] != group) {
        // The group changed, redraw the whole screen
        events.dispatch(Event::redrawScreen());
      } else {
        // Moved within the group
        drawCell(oldCursorCol, oldCursorRow, CellState::normal);
        drawCell(cursorCol, cursorRow, CellState::focus);
        drawCursor(cursorCol, cursorRow);
      }
    }
    return true;
  }

  return false;
}
