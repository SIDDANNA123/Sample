#ifndef APP_LOG_H
#define APP_LOG_H

#include <stdio.h>

/* Log levels */
#define LOG_LEVEL_NONE   0
#define LOG_LEVEL_INFO   1
#define LOG_LEVEL_DEBUG  2

/* Select log level here */
#define LOG_LEVEL LOG_LEVEL_INFO

#if (LOG_LEVEL >= LOG_LEVEL_DEBUG)
  #define LOG_DEBUG(...) printf(__VA_ARGS__)
#else
  #define LOG_DEBUG(...)
#endif

#if (LOG_LEVEL >= LOG_LEVEL_INFO)
  #define LOG_INFO(...) printf(__VA_ARGS__)
#else
  #define LOG_INFO(...)
#endif

#endif /* APP_LOG_H */
