/**
 *   Copyright © 2025 Damien Boisvert
 *   Some Rights Reserved.
 *
\/   This source code is licensed under the MIT License.
 *   Permission is hereby granted, free of charge, to any person obtaining a copy
 *   of this software and associated documentation files (the "Software"), to deal
 *   in the Software without restriction, including without limitation the rights
 *   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *   copies of the Software, and to permit persons to whom the Software is
 *   furnished to do so, subject to the following conditions:
 *   The above copyright notice and this permission notice shall be included in
 *   all copies or substantial portions of the Software.
*/

#include "Logger.h"

namespace logger
{
void logImpl(Level level, const char* text, const char* file, int line, const char* function)
{
    logNumber++;
    char buffer[WHEEZER_MAX_LOG_LENGTH];

    snprintf(buffer, sizeof(buffer), "\r[%d] %s:%s:%d [%s]  %s", (int)millis(), file, function,
             line, levelToString(level), text);

    Serial.println(buffer);
}

void logImplV(Level level, const char* file, int line, const char* function, const char* fmt,
              va_list args)
{
    char msg[WHEEZER_MAX_LOG_LENGTH];
    vsnprintf(msg, sizeof(msg), fmt, args);
    logImpl(level, msg, file, line, function);
}

void logImplF(Level level, const char* file, int line, const char* function, const char* fmt, ...)
{
    char msg[WHEEZER_MAX_LOG_LENGTH];

    va_list args;
    va_start(args, fmt);
    vsnprintf(msg, sizeof(msg), fmt, args);
    va_end(args);

    logImpl(level, msg, file, line, function);
}
} // namespace logger