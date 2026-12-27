#ifndef DIFF_WORKER_H
#define DIFF_WORKER_H

#include <string>

#include "ADiffViewArgs.h"
#include "CmdCloseWindow.h"
#include "CmdOpenWindow.h"
#include "DiffDocument.h"
#include "DiffOutputFileAmiga.h"
#include "DiffInputFileAmiga.h"
#include "DiffWindow.h"
#include "DiffProgressReporter.h"
#include "FilesWindow.h"
#include "ProgressWindow.h"
#include "StopWatch.h"
#include "WorkerBase.h"

/**
 * Class to perform the diff as a background process. Also managing
 * the opening and closing of the required windows to e.g. display the
 * file differences.
 *
 * @author Uwe Rosner
 * @date 26/10/2018
 */
class DiffWorker : public WorkerBase
{
public:
  DiffWorker(std::string& leftFilePath,
             std::string& rightFilePath,
             DiffWindow& diffWindow,
             ProgressWindow& progressWindow,
             CmdOpenWindow& cmdOpenFilesWindow,
             CmdCloseWindow& cmdCloseFilesWindow,
             MsgPort* pProgressPort,
             bool& isCancelRequested,
             bool& isExitAllowed,
             volatile bool& isCompareRunning,
             const ADiffViewArgs& args);

  virtual ~DiffWorker();

  /**
   * Opens the ProgressWindow, closes the other windows and then starts
   * the compare as background process. Must be called from the UI task:
   * so no more events are handled for the DiffWindow when the worker
   * deletes the old document.
   *
   * @returns
   * false if a compare is already running or if the background process
   * could not be started.
   */
  bool startCompare();

  DiffDocument* getDiffDocument();

  /**
   * Returns the number of the current DiffDocument or 0 if there is none.
   */
  unsigned long getDiffDocumentNumber() const;

private:
  std::string& m_LeftSrcFilePath;
  std::string& m_RightSrcFilePath;
  DiffProgressReporter m_Progress;
  StopWatch m_StopWatch;
  DiffWindow& m_DiffWindow;
  ProgressWindow& m_ProgressWindow;
  CmdOpenWindow& m_CmdOpenFilesWindow;
  CmdCloseWindow& m_CmdCloseFilesWindow;
  bool& m_IsCancelRequested;
  bool& m_IsExitAllowed;

  const ADiffViewArgs& m_Args;

  DiffDocument* m_pDiffDocument;

  /**
   * Performs the diff using LeftFilePath and RightFilePath as input
   * files. After the the diff is successfully created, the resulting
   * diff can be retrieved using LeftFileDiff and RightFileDiff in
   * the host application.
   *
   * Runs in the background process, see startCompare().
   *
   * @returns
   * When successful: true; false else.
   */
  bool compare();

  /**
   * @implements abstract method from WorkerBase.
   *
   * Here the diff is calculated, the display window opened etc.
   */
  void doWork();

};

#endif
