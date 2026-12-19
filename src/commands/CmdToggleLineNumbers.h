#ifndef CMD_TOGGLE_LINE_NUMBERS_H
#define CMD_TOGGLE_LINE_NUMBERS_H

#include "MenuBase.h"
#include "CommandBase.h"
#include "DiffWindow.h"
#include "DiffWorker.h"

/**
 * Command to enable / disable the line numbers
 *
 * It will redisplay the DiffDocument in DiffWindow with the line numbers enabled
 * or disabled, according to the former state.
 *
 * @author Uwe Rosner
 * @date 19/12/2026
 */
class CmdToggleLineNumbers : public CommandBase
{
public:
  CmdToggleLineNumbers(std::vector<WindowBase*>* pAllWindowsVector,
                       DiffWindow& diffWindow,
                       DiffWorker& diffWorker);

  virtual ~CmdToggleLineNumbers();
  virtual void Execute(struct Window* pActiveWindow);

private:
  DiffWindow& m_DiffWindow;
  DiffWorker& m_DiffWorker;
};

#endif
