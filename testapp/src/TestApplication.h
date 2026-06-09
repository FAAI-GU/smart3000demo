#ifndef TEST_APPLICATION_H
#define TEST_APPLICATION_H

#include "Application.h"
#include "TestProcess.h"

/**
 * Simple Test Application for Smart3000 AIBASE framework.
 * 
 * This app subscribes to camera image data, logs basic info,
 * and demonstrates the minimal structure needed for an AIBASE app.
 * No model inference is performed — it's purely a test/placeholder.
 */
class TestApplication : public Application
{
public:
    TestApplication(std::string chn);
    virtual ~TestApplication();

    // --- Required Application overrides ---
    virtual int Init() override;
    virtual int Uninit() override;
    virtual int SubscribeEvent() override;
    virtual int CancelSubscribeEvent() override;
    virtual int Process(std::shared_ptr<Message> msg) override;

    // --- Alarm/event reporting ---
    virtual void Report(std::vector<ObjInfo> &objs, MediaBufferPtr buf) override;
    virtual void ObjInfo2Meta(ObjInfo &obj, MediaMetaPtr meta) override;

private:
    std::string m_channel;          // Channel identifier
    TestProcess  m_process;         // Event processing logic
    int          m_frame_count;     // Simple frame counter
    int          m_analyze_fps;     // Analysis frame rate
    bool         m_initialized;     // Init flag
};

#endif // TEST_APPLICATION_H