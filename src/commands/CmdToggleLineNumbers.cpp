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

void CmdToggleLineNumbers::Execute(struct Window* pActiveWindow) 
{
  DiffDocument* pDocument = m_DiffWorker.getDiffDocument();
  if(pDocument == NULL)
  {
    return;
  }
  
  //pDocument->setTabulatorSize(m_TabulatorWidth);
  //m_DiffWindow.setTabulatorSize(m_TabulatorWidth);
}
