#ifndef WORKER_BASE_H
#define WORKER_BASE_H

#include <dos/dosextens.h>
#include <exec/ports.h>

#include "WorkerStartupMsg.h"

/**
 * This is an abstract class to provide background worker functionality
 * e.g. for time-consuming operations.
 *
 * @author Uwe Rosner
 * @date 24/01/2019
 */
class WorkerBase
{
public:

  /**
   * @param isRunning
   * Is set to true by run() and back to false when the background
   * process has completed its work (successfully or not).
   */
  WorkerBase(volatile bool& isRunning);
  virtual ~WorkerBase();

  /**
   * Creates and starts the background process.
   *
   * @returns
   * false if the process could not be started or if the previous one is
   * still running.
   */
  bool run();

protected:
  WorkerStartupMsg* m_pStartupMsg;
  struct MsgPort* m_pReplyPort;
  volatile bool& m_IsRunning;

  /**
   * Method to perform the time consuming background work.
   * Must be implemented by inheriting classes.
   */
  virtual void doWork() = 0;

private:
  struct Process* m_pBackgrProcess;
  bool m_IsExitRequested;

  static void startup();
};

#endif
