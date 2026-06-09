#ifndef TESTAPP_H
#define TESTAPP_H

#include <memory>
#include <string>
#include <vector>

// Forward declarations (matching AiBase framework)
class Application;
class Message;
class MediaBuffer;
class MediaMeta;

// App entry point declarations
extern "C" {
    Application* create(const std::string& chn);
    void destroy(Application* app);
    const char* version();
}

// Test Application Class
class TestApplication : public Application {
public:
    TestApplication(const std::string& chn);
    virtual ~TestApplication();

    // Lifecycle methods
    virtual int Init() override;
    virtual int Uninit() override;
    virtual int SubscribeEvent() override;
    virtual int CancelScribeEvent() override;
    
    // Main processing method
    virtual int Process(std::shared_ptr<Message> msg) override;

private:
    void ReportTestAlarm(std::shared_ptr<MediaBuffer> buf);
    void Log(const std::string& message);
    
    std::string m_channel_id;
    int m_frame_count;
    bool m_initialized;
};

#endif