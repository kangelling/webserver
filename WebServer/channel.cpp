#include "Channel.h"

#include <unistd.h>
#include <cstdlib>
#include <iostream>
#include <queue>

Channel::Channel(EventLoop *loop) 
    : loop_(loop), fd_(-1), events_(0), revents_(0), lastEvents_(0) {}
Channel::Channel(EventLoop *loop, int fd)
    : loop_(loop), fd_(fd), events_(0), revents_(0), lastEvents_(0) {}
Channel::~Channel() {
    // if (fd_ != -1) {
    //     close(fd_);
    //     fd_ = -1;
    // }
}
int Channel::getFd(){
    return fd_;
}
void Channel::setFd(int fd) { fd_ = fd; }

void Channel::handleRead(){
    if (readHandler_){
        readHandler_();
    } else {
        std::cerr << "Read handler is not set!" << std::endl;
    }
}
void Channel::handleWrite() {
  if (writeHandler_) {
    writeHandler_();
  }else {
    std::cerr << "Write handler is not set!" << std::endl;
  }
}

void Channel::handleConn() {
  if (connHandler_) {
    connHandler_();
  }else {
    std::cerr << "Connection handler is not set!" << std::endl;
  }
}