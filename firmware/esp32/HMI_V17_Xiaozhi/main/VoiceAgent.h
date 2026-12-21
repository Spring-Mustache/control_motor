#pragma once
#include "VoiceSnapshot.h"
namespace voice {
// UI task only: poll permission and publish H1 copy, then explicit tap.
void poll(bool aiVisible,bool wifiConnected,const Snapshot& snapshot);
void tap();
void stopRecording();
void cancelSession();
bool isBusy();
bool isListening();
void setVolume(int vol);
int volume();
void status(char* dst,size_t capacity);
const char* button();
}
