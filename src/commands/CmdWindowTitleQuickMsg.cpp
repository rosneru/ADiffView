#include <intuition/intuition.h>

#include "CmdWindowTitleQuickMsg.h"


CmdWindowTitleQuickMsg::CmdWindowTitleQuickMsg(std::vector<WindowBase*>* pAllWindowsVector,
                                               DiffWindow& diffWindow)
  : CommandBase(pAllWindowsVector),
    m_DiffWindow(diffWindow)
{
}

CmdWindowTitleQuickMsg::~CmdWindowTitleQuickMsg()
{

}

void CmdWindowTitleQuickMsg::setTitleMessage(const std::string message)
{
  m_Message = message;
}

void CmdWindowTitleQuickMsg::Execute(struct Window* pActiveWindow)
{

  if(m_Message.length() > 0)
  {
    std::string newTitle = "ADiffView: ";
    newTitle += m_Message;
    m_DiffWindow.setTitleQuickMsg(newTitle.c_str());
  }
  else
  {
    // No message: Reset window title to its original
    m_DiffWindow.setTitle(NULL);
  }
}
