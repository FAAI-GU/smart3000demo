#ifndef MEDIA_BUFFER_H
#define MEDIA_BUFFER_H

#include <memory>
#include <cstdint>
#include <string>

/**
 * Media buffer for storing image/video data in AIBASE framework.
 */
class MediaBuffer
{
public:
    MediaBuffer() = default;
    virtual ~MediaBuffer() = default;

    uint8_t* GetData() { return m_data; }
    size_t GetSize() const { return m_size; }
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    
    void SetData(uint8_t* data) { m_data = data; }
    void SetSize(size_t size) { m_size = size; }
    void SetWidth(int w) { m_width = w; }
    void SetHeight(int h) { m_height = h; }

private:
    uint8_t* m_data = nullptr;
    size_t m_size = 0;
    int m_width = 0;
    int m_height = 0;
};

typedef std::shared_ptr<MediaBuffer> MediaBufferPtr;

/**
 * Media metadata for storing object detection results.
 */
class MediaMeta
{
public:
    MediaMeta() = default;
    virtual ~MediaMeta() = default;

    void setString(const std::string& key, const std::string& value) {}
    void setFloat(const std::string& key, float value) {}
    void setInt(const std::string& key, int value) {}
};

typedef std::shared_ptr<MediaMeta> MediaMetaPtr;

#endif // MEDIA_BUFFER_H

