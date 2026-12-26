#ifndef CMD_WINDOW_TITLE_QUICK_MSG_H
#define CMD_WINDOW_TITLE_QUICK_MSG_H

#include <string>

#include "CommandBase.h"
#include "DiffWindow.h"

/**
 * Command to display a message in the title of the `DiffWindow` for a short
 * time.
 *
 * @author Uwe Rosner
 * @date 28/11/2021
 */
class CmdWindowTitleQuickMsg : public CommandBase
{
public:
  CmdWindowTitleQuickMsg(std::vector<WindowBase*>* pAllWindowsVector,
                         DiffWindow& diffWindow);
  virtual ~CmdWindowTitleQuickMsg();

  virtual void Execute(struct Window* pActiveWindow);

  void setTitleMessage(const std::string message);

private:
  DiffWindow& m_DiffWindow;
  std::string m_Message;
};

#endif
