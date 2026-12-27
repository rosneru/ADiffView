#ifndef TEXT_FINDER_H
#define TEXT_FINDER_H

#include <string>
#include "CmdWindowTitleQuickMsg.h"
#include "DiffDocument.h"
#include "DiffFileSearchEngine.h"
#include "DiffWindow.h"
#include "DiffWorker.h"
#include "SearchOptions.h"



/**
 * This class exposes methods to set search parameters (The 
 * 'Search text', the 'isCaseIgnored' property and the 'location' 
 * property). 
 * 
 * Whenever such a parameter is set and its value changed from the 
 * formerly set one a new search is performed in the DiffDocument which 
 * is currently opened in DiffWorker.
 * 
 * Additionally, methods are provided to navigate between search results
 * in the DiffWindow.
 *
 * While a compare is running the setters and the display methods do
 * nothing, because the worker deletes and re-creates the DiffDocument.
 *
 * @author Uwe Rosner
 * @date 12/04/2021
 */
class TextFinder
{
public:
  TextFinder(DiffWorker& diffWorker,
             DiffWindow& diffWindow,
             unsigned long tabSize,
             CmdWindowTitleQuickMsg& cmdWindowTitleQuickMsg,
             const volatile bool& isCompareRunning);

  virtual ~TextFinder();

  void markAllResults();

  bool displayFirstResult(bool doSignalIfNoResultFound = true);
  bool displayLastResult(bool doSignalIfNoResultFound = true);
  bool displayNextResult(bool doSignalIfNoResultFound = true,
                         bool dontSkipCurrentPage = false);
  bool displayPrevResult(bool doSignalIfNoResultFound = true);

  bool isFormerResultDisplayed() const;

  /**
   * Get the current 'Text to search for'
   */
  const char* getSearchText() const;

  /**
   * Set the 'Text to search for'. If this differs from the text
   * formerly set, a new search is performed.
   */
  void setSearchText(const char* pSearchText);

  /**
   * Get the current 'Is case ignored' property.
   */
  bool isCaseIgnored() const;

  /**
   * Set the 'Is case ignored'. If the new value differs from the
   * formerly set value, a new search is performed.
   */
  void setCaseIgnored(bool isCaseIgnored);

  /**
   * Get the current 'Search location' property.
   */
  SearchLocation getLocation() const;

  /**
   * Set the 'Search location'. If the new value differs from the
   * formerly set value, a new search is performed.
   */
  void setLocation(SearchLocation location);

private:
  DiffWorker& m_DiffWorker;
  DiffWindow& m_DiffWindow;
  unsigned long m_TabSize;
  CmdWindowTitleQuickMsg& m_CmdWindowTitleQuickMsg;
  const volatile bool& m_IsCompareRunning;

  DiffDocument* m_pDiffDocument;
  unsigned long m_DiffDocumentNumber;
  DiffFileSearchEngine* m_pSearchEngine;
  DiffFileSearchEngine* m_pNewSearchEngine;

  DiffFileSearchResult* m_pFormerResult;

  /**
   * Perform a new search (by craeting a new  search engine) if the
   * document has changed.
   */
  void applyDocumentChanged();

  /**
   * Apply a new search engine if one exists but remembers the search 
   * result of the former search engine if one exists.
   */
  void applyNewSearchEngine();

  void signalNoResultFound();
  void scrollToNewResult(DiffFileSearchResult* pResult);

  DiffFileSearchEngine* createNewSearchEngine(const char* pSearchText, 
                                              bool isCaseIgnored, 
                                              SearchLocation location);

  bool hasDiffDocumentChanged() const;
};

#endif
