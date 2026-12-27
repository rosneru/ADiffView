#include "CmdCompare.h"

CmdCompare::CmdCompare(std::vector<WindowBase*>* pAllWindowsVector,
                 DiffWorker& diffWorker)
  : CommandBase(pAllWindowsVector),
    m_DiffWorker(diffWorker)
{

}

CmdCompare::~CmdCompare()
{

}

void CmdCompare::Execute(struct Window* pActiveWindow)
{
  // Starts the diff as asynchronous background process
  m_DiffWorker.startCompare();
}
