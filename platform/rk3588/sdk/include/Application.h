#ifndef APPLICATION_H
#define APPLICATION_H

#include <string>
#include <memory>
#include <vector>
#include "Message.h"
#include "MediaBuffer.h"
#include "ObjInfo.h"

/**
 * Base Application class for AIBASE framework.
 * All plugins must inherit from this class and implement the virtual methods.
 */
class Application
{
public:
    Application(const std::string& chn) : m_channel(chn) {}
    virtual ~Application() = default;

    // Lifecycle methods
    virtual int Init() = 0;
    virtual int Uninit() = 0;
    virtual int SubscribeEvent() = 0;
    virtual int CancelSubscribeEvent() = 0;
    
    // Main processing method
    virtual int Process(std::shared_ptr<Message> msg) = 0;

    // Alarm/event reporting
    virtual void Report(std::vector<ObjInfo> &objs, MediaBufferPtr buf) {}
    virtual void ObjInfo2Meta(ObjInfo &obj, MediaMetaPtr meta) {}

    // Helper methods
    void Subscribe(const std::string& event_name) {}
    void CancelSubscribe(const std::string& event_name) {}
    
    const std::string& GetChannel() const { return m_channel; }

protected:
    std::string m_channel;
};

typedef std::shared_ptr<Application> ApplicationPtr;

#endif // APPLICATION_H
