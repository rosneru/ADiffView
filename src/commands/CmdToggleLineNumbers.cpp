#include "MenuBase.h"

#include "CmdToggleLineNumbers.h"

CmdToggleLineNumbers::CmdToggleLineNumbers(std::vector<WindowBase*>* pAllWindowsVector,
                                           DiffWindow& diffWindow,
                                           DiffWorker& diffWorker)
  : CommandBase(pAllWindowsVector),
    m_DiffWindow(diffWindow),
    m_DiffWorker(diffWorker)
{

}


CmdToggleLineNumbers::~CmdToggleLineNumbers()
{
}
#include <stdio.h>
void CmdToggleLineNumbers::Execute(struct Window* pActiveWindow) 
{
  DiffDocument* pDocument = m_DiffWorker.getDiffDocument();
  if(pDocument == NULL)
  {
    return;
  }
  
  MenuBase* pMenu = m_DiffWindow.getMenu();
  if(pMenu == NULL)
  {
    return;
  }

  WORD dummy;
  struct MenuItem* pItem = pMenu->FindItemByUserData(this, dummy);
  if(pItem->Flags & CHECKED)
  {
    // Häkchen wurde gerade gesetzt: Zeilennummern einschalten
    pDocument->setLineNumbersEnabled(true);
  }
  else
  {
    // Häkchen wurde gerade entfernt: Zeilennummern ausschalten
    pDocument->setLineNumbersEnabled(false);
  }

  // Setting the document again triggers a complete re-rendering of the text 
  // ares with/without the line numbers block at the left
  m_DiffWindow.setDocument(pDocument, true);
}
