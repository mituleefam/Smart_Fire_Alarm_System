// actuators.h
#pragma once
void actuatorsSetup();
void actuatorsLoop();
void actuatorsHandleCommand(const char* topic, const char* payload);  // gắn vào netOnCommand
void actuatorsPublishState();                                          // gắn vào netOnConnect
