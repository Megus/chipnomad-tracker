#ifndef __SCREEN_SELECT_FX_H__
#define __SCREEN_SELECT_FX_H__

#include <vector>
#include "screen.h"

class ScreenSelectFX : public Screen {
  public:
    ScreenSelectFX(TrackerState& state, EventDispatcher& dispatcher, Gfx& gfx): Screen(state, dispatcher, gfx) {
      rowGroups.reserve(20);
      columnCounts.reserve(20);
      groupStartRows.reserve(3);
      groupToFXGroups.reserve(3);
    };

    void setup(const ScreenData& input) override;
    int getRowCount() override { return rowGroups.size(); };
    int getColumnCount(int row) override { return columnCounts[row]; };

    void drawStatic() override;
    void drawCursor(int col, int row) override;
    void drawRowHeader(int row, CellState state) override;
    void drawCell(int col, int row, CellState state) override;

    bool onEvent(const Event& e) override;

  protected:
    uint8_t instrumentIdx;

    std::vector<int> rowGroups = std::vector<int>();
    std::vector<int> columnCounts = std::vector<int>();
    std::vector<int> groupStartRows = std::vector<int>();
    std::vector<int> groupToFXGroups = std::vector<int>();

    void fillGroupMapping(int fxGroupIdx);
    int getGroupY(int group);
};

#endif // __SCREEN_SELECT_FX_H__