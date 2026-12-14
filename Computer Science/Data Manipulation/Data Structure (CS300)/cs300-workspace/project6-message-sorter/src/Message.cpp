/**
 * @file Message.cpp
 * @brief Implementation of the Message class.
 */
#include "Message.h"

Message::Message(long arrivalTime, const std::string& sender, const std::string& subject) {
  this -> sender = sender;
  this -> subject = subject;
  this -> arrivalTime = arrivalTime;
}

long Message::getArrivalTime() const {
  return arrivalTime;
}

std::string Message::getSender() const {
  return sender;
}

std::string Message::getSubject() const {
  return subject;
}

bool Message::operator<(const Message& other) const {
  return subject < other.subject;
}
