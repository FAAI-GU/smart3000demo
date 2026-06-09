#include "testapp.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <chrono>
#include <thread>

// AiBase framework includes (adjust paths as needed)
#include "application.h"
#include "message.h"
#include "media_buffer.h"
#include "media_meta.h"

// Implementation of exported functions
extern "C" {
    Application* create(const std::string& chn) {
        std::cout << "[TESTAPP] create() called for channel: " << chn << std::endl;
        return new TestApplication(chn);
    }

    void destroy(Application* app) {
        std::cout << "[TESTAPP] destroy() called" << std::endl;
        delete app;
    }

    const char* version() {
        return "1.0.0";
    }
}

// TestApplication Implementation
TestApplication::TestApplication(const std::string& chn)
    : m_channel_id(chn)
    , m_frame_count(0)
    , m_initialized(false) {
    
    Log("TestApplication constructor called for channel: " + chn);
}

TestApplication::~TestApplication() {
    Log("TestApplication destructor called");
}

void TestApplication::Log(const std::string& message) {
    time_t now = time(nullptr);
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    
    std::cout << "[TESTAPP][" << timestamp << "] " << message << std::endl;
    
    // Also write to syslog or file for debugging
    std::ofstream log("/tmp/testapp.log", std::ios::app);
    if (log.is_open()) {
        log << "[" << timestamp << "] " << message << std::endl;
        log.close();
    }
}

int TestApplication::Init() {
    Log("Init() - Initializing test application");
    
    // Read custom parameters (will come from config.json)
    // These can be accessed through the base class methods
    Log("Channel ID: " + m_channel_id);
    
    // Simulate loading configuration
    int report_interval = 5;  // Default
    std::string test_param = GetParam("test_string", "default_value");
    int test_number = GetParam("test_number", 100);
    
    Log("Test param string: " + test_param);
    Log("Test param number: " + std::to_string(test_number));
    
    m_initialized = true;
    Log("Init() completed successfully");
    
    return 0;  // 0 = success
}

int TestApplication::Uninit() {
    Log("Uninit() - Cleaning up test application");
    m_initialized = false;
    Log("Uninit() completed");
    return 0;
}

int TestApplication::SubscribeEvent() {
    Log("SubscribeEvent() - Subscribing to image data");
    
    // Subscribe to camera image data
    // The event type for image frames (adjust based on framework)
    Subscribe("image_frame");
    
    // Optional: Subscribe to other events
    // Subscribe("alarm_event");
    
    Log("SubscribeEvent() - Subscription successful");
    return 0;
}

int TestApplication::CancelScribeEvent() {
    Log("CancelScribeEvent() - Unsubscribing from events");
    
    // Unsubscribe from all events
    Unsubscribe("image_frame");
    
    Log("CancelScribeEvent() - Unsubscribed");
    return 0;
}

int TestApplication::Process(std::shared_ptr<Message> msg) {
    if (!m_initialized) {
        Log("Process() called but app not initialized");
        return -1;
    }
    
    m_frame_count++;
    
    // Log every 30 frames to avoid log spam
    if (m_frame_count % 30 == 0) {
        Log("Process() - Processing frame #" + std::to_string(m_frame_count));
    }
    
    // Check message type
    std::string msg_type = msg->GetType();
    
    if (msg_type == "image_frame") {
        // Get the media buffer containing the frame
        auto buffer = msg->GetData<MediaBuffer>();
        
        if (buffer) {
            // Get frame info
            int width = buffer->GetWidth();
            int height = buffer->GetHeight();
            int format = buffer->GetFormat();
            
            if (m_frame_count % 30 == 0) {
                Log("  Frame: " + std::to_string(width) + "x" + 
                    std::to_string(height) + ", format=" + std::to_string(format));
            }
            
            // Simulate detection every 150 frames (~5 seconds at 30fps)
            if (m_frame_count % 150 == 0) {
                Log("  Simulating detection event!");
                ReportTestAlarm(buffer);
            }
        }
    } 
    else {
        // Unknown message type
        if (m_frame_count % 100 == 0) {
            Log("Process() - Received unknown message type: " + msg_type);
        }
    }
    
    return 0;  // 0 = success
}

void TestApplication::ReportTestAlarm(std::shared_ptr<MediaBuffer> buf) {
    Log("Reporting test alarm!");
    
    // Create media meta object for the alarm
    auto meta = std::make_shared<MediaMeta>();
    
    // Add alarm information
    meta->SetString("alarm_type", "test_alarm");
    meta->SetString("alarm_message", "Test detection from custom app");
    meta->SetInt("alarm_id", m_frame_count / 150);
    meta->SetInt("confidence", 95);
    meta->SetString("channel_id", m_channel_id);
    
    // Add timestamp
    time_t now = time(nullptr);
    meta->SetInt("timestamp", now);
    
    // Add bounding box (simulated)
    std::vector<int> bbox = {100, 100, 200, 200};  // x, y, width, height
    meta->SetIntArray("bbox", bbox);
    
    // Report to the framework
    // This will broadcast to registered listeners (like UI, alarm handler)
    Report(meta, buf);
    
    // Write to our own log file
    std::ofstream alarm_log("/tmp/testapp_alarms.log", std::ios::app);
    if (alarm_log.is_open()) {
        alarm_log << "[" << now << "] Test alarm reported on channel " 
                  << m_channel_id << std::endl;
        alarm_log.close();
    }
    
    Log("Test alarm reported successfully");
}