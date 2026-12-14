/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "oh_log.h"
#include "hiview_log.h"

#include <atomic>
#include <cstdarg>

#ifdef __cplusplus
extern "C" {
#endif

static std::atomic<OH_LOG_Level> g_minLogLevel{OH_LOG_LEVEL_DEBUG};

static inline bool IsValidLevel(OH_LOG_Level level)
{
    return (level >= OH_LOG_LEVEL_DEBUG) && (level <= OH_LOG_LEVEL_FATAL);
}

int32_t OH_LOG_Print(int32_t type, OH_LOG_Level level, uint32_t domain,
                     const char *tag, const char *fmt, ...)
{
    (void)type;
    if ((tag == nullptr) || (fmt == nullptr) || !IsValidLevel(level)) {
        return -1;
    }
    if (level < g_minLogLevel.load(std::memory_order_relaxed)) {
        return 0;
    }

    va_list ap;
    va_start(ap, fmt);
    int ret = HiLogPrintArgs(LOG_CORE, static_cast<LogLevel>(level), domain, tag, fmt, ap);
    va_end(ap);
    return static_cast<int32_t>(ret);
}

void OH_LOG_SetMinLogLevel(OH_LOG_Level level)
{
    if (IsValidLevel(level)) {
        g_minLogLevel.store(level, std::memory_order_relaxed);
    }
}

#ifdef __cplusplus
}
#endif
