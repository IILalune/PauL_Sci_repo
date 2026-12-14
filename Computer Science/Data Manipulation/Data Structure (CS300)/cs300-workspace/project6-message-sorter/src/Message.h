/**
 * @file Message.h
 * @brief A message received by the message sorter.
 */
#ifndef MESSAGE_H_
#define MESSAGE_H_

#include <string>

/**
 * Stores the arrival time, sender, and subject of one message.
 *
 * Messages compare by subject only. Arrival time and sender are retained for
 * display, while the stable list merge sort preserves arrival order for equal
 * subjects.
 */
class Message {
        public:
                /** Creates a message with its three fields. */
                Message(long arrivalTime, const std::string& sender, const std::string& subject);

                /** @return the message arrival time in seconds. */
                long getArrivalTime() const;
                /** @return the sender address. */
                std::string getSender() const;
                /** @return the message subject. */
                std::string getSubject() const;

                /** @return true exactly when this subject sorts before other's subject. */
                bool operator<(const Message& other) const;

        private:
                long arrivalTime;
                std::string sender;
                std::string subject;
};

#endif  // MESSAGE_H_
