#ifndef MESSAGE_H
#define MESSAGE_H

#include <memory>
#include <string>
#include "MediaBuffer.h"

/**
 * Message base class for event passing in AIBASE framework.
 */
class Message
{
public:
    Message() = default;
    virtual ~Message() = default;

    virtual const std::string& GetType() const
    {
        static std::string type = "Message";
        return type;
    }

    virtual MediaBufferPtr GetBuffer() { return nullptr; }
};

typedef std::shared_ptr<Message> MessagePtr;

#endif // MESSAGE_H

