#ifndef TEST_PROCESS_H
#define TEST_PROCESS_H

#include "ObjInfo.h"
#include "MediaBuffer.h"
#include <vector>
#include <string>

/**
 * Simple test event processor.
 * Handles alarm filtering and reporting strategy.
 */
class TestProcess
{
public:
    TestProcess()
        : m_report_mode(1)        // 0=smart, 1=scheduled
        , m_report_interval(3)    // seconds
        , m_score_threshold(50)   // minimum score (0-100)
        , m_last_report_time(0)
    {}

    ~TestProcess() = default;

    /**
     * Check if an alarm should be reported based on strategy.
     * Returns true if the alarm passes all filters.
     */
    bool ShouldReport(const ObjInfo &obj)
    {
        // Score filter
        float score_pct = obj.score * 100.0f;
        if (score_pct < m_score_threshold) {
            return false;
        }

        // Time-based filter (scheduled reporting)
        if (m_report_mode == 1) {
            time_t now = time(nullptr);
            if (now - m_last_report_time < m_report_interval) {
                return false;
            }
            m_last_report_time = now;
        }

        return true;
    }

    void SetReportMode(int mode)       { m_report_mode = mode; }
    void SetReportInterval(int sec)    { m_report_interval = sec; }
    void SetScoreThreshold(int score)  { m_score_threshold = score; }

private:
    int   m_report_mode;
    int   m_report_interval;
    int   m_score_threshold;
    time_t m_last_report_time;
};

#endif // TEST_PROCESS_H