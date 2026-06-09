#include "TestApplication.h"
#include <cstdio>
#include <ctime>
#include <cstring>

// ============================================================
// Required C interface — AIBASE core loads these via dlsym
// ============================================================

extern "C" Application* create(std::string chn)
{
    return new TestApplication(chn);
}

extern "C" void destroy(Application* app)
{
    delete app;
}

extern "C" const char* version()
{
    return "1.0.0";
}

// ============================================================
// TestApplication Implementation
// ============================================================

TestApplication::TestApplication(std::string chn)
    : Application(chn)
    , m_channel(chn)
    , m_frame_count(0)
    , m_analyze_fps(1)   // Default: analyze 1 frame per second
    , m_initialized(false)
{
    printf("[TestApp] Constructor called, channel=%s\n", chn.c_str());
}

TestApplication::~TestApplication()
{
    printf("[TestApp] Destructor called\n");
    if (m_initialized) {
        Uninit();
    }
}

int TestApplication::Init()
{
    printf("[TestApp] Init() called\n");

    // Read analyze FPS from app parameters (set in config.json)
    // The Application base class provides access to params via GetParam()
    // For simplicity, we use a default value
    m_analyze_fps = 1;
    m_frame_count = 0;
    m_initialized = true;

    printf("[TestApp] Initialized successfully, analyze_fps=%d\n", m_analyze_fps);
    return 0;
}

int TestApplication::Uninit()
{
    printf("[TestApp] Uninit() called\n");
    m_initialized = false;
    return 0;
}

int TestApplication::SubscribeEvent()
{
    printf("[TestApp] SubscribeEvent() called\n");

    // Subscribe to camera image data
    // The event name "image" tells AIBASE we want raw camera frames
    Subscribe("image");

    printf("[TestApp] Subscribed to 'image' events\n");
    return 0;
}

int TestApplication::CancelSubscribeEvent()
{
    printf("[TestApp] CancelSubscribeEvent() called\n");

    CancelSubscribe("image");

    printf("[TestApp] Unsubscribed from 'image' events\n");
    return 0;
}

int TestApplication::Process(std::shared_ptr<Message> msg)
{
    if (!msg) {
        return -1;
    }

    m_frame_count++;

    // Log every N frames (based on analyze_fps) to avoid spam
    int log_interval = 30 / m_analyze_fps;  // Roughly every second at 30fps
    if (log_interval < 1) log_interval = 1;

    if (m_frame_count % log_interval == 0) {
        printf("[TestApp] Process() frame #%d, channel=%s, msg_type=%s\n",
               m_frame_count,
               m_channel.c_str(),
               msg->GetType().c_str());

        // Try to extract image buffer from message
        MediaBufferPtr buf = msg->GetBuffer();
        if (buf) {
            printf("[TestApp]   -> Buffer received: size=%d, width=%d, height=%d\n",
                   buf->GetSize(),
                   buf->GetWidth(),
                   buf->GetHeight());
        }
    }

    // Periodic test alarm (every 300 frames ≈ every 10 seconds at 30fps)
    // This tests the Report/ObjInfo2Meta pipeline
    if (m_frame_count % 300 == 0) {
        printf("[TestApp] Generating test alarm event at frame #%d\n", m_frame_count);

        // Create a test object detection result
        std::vector<ObjInfo> objs;
        ObjInfo test_obj;
        test_obj.label = "test_object";
        test_obj.score = 0.95f;
        test_obj.rect.x = 100;
        test_obj.rect.y = 100;
        test_obj.rect.width = 200;
        test_obj.rect.height = 200;
        objs.push_back(test_obj);

        MediaBufferPtr buf = msg->GetBuffer();
        Report(objs, buf);
    }

    return 0;
}

void TestApplication::Report(std::vector<ObjInfo> &objs, MediaBufferPtr buf)
{
    printf("[TestApp] Report() called with %zu objects\n", objs.size());

    for (size_t i = 0; i < objs.size(); i++) {
        printf("[TestApp]   Object[%zu]: label=%s, score=%.2f, rect=(%d,%d,%d,%d)\n",
               i,
               objs[i].label.c_str(),
               objs[i].score,
               objs[i].rect.x,
               objs[i].rect.y,
               objs[i].rect.width,
               objs[i].rect.height);

        // Convert to MediaMeta so other apps can receive this alarm
        MediaMetaPtr meta = std::make_shared<MediaMeta>();
        ObjInfo2Meta(objs[i], meta);
    }

    // Call base class Report to broadcast the event
    Application::Report(objs, buf);
}

void TestApplication::ObjInfo2Meta(ObjInfo &obj, MediaMetaPtr meta)
{
    if (!meta) return;

    meta->setString("label", obj.label);
    meta->setFloat("score", obj.score);
    meta->setInt("x", obj.rect.x);
    meta->setInt("y", obj.rect.y);
    meta->setInt("width", obj.rect.width);
    meta->setInt("height", obj.rect.height);

    printf("[TestApp] ObjInfo2Meta: label=%s, score=%.2f\n",
           obj.label.c_str(), obj.score);
}