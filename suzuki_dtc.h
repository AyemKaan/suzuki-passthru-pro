// SPDX-License-Identifier: GPL-3.0-only
// Suzuki PassThru Pro (J2534 Diagnostic Suite)
// Copyright (C) 2026 Ayem Kaan Yildirim <https://kaanyildirim.com>
// Repository: https://github.com/AyemKaan/suzuki-passthru-pro
// Licensed under the GNU General Public License v3.0 (see LICENSE).
// Additional Term (GPL-3.0 Section 7(b)): Author attributions and Appropriate Legal Notices (Ayem Kaan Yildirim, kaanyildirim.com, repository URL) must be preserved in source and UI.

#pragma once
#include <array>
#if __has_include("suzuki_dtc.generated.h")
#define SUZUKI_HAS_GENERATED_DTC 1
#include "suzuki_dtc.generated.h"
#else
#define SUZUKI_HAS_GENERATED_DTC 0
struct DbDtcDefinition { int id; const char* code; const char* tr; const char* en; };
struct DbDtcLink { int variantId, dtcId; };
static const std::array<DbDtcDefinition, 0> kDbDtcDefinitions{};
static const std::array<DbDtcLink, 0> kDbDtcLinks{};
#endif

inline bool LookupDbDtcText(int variantId, const std::string& code, std::string& trOut, std::string& enOut) {
    trOut.clear();
    enOut.clear();
    if (variantId > 0) {
        for (const auto& definition : kDbDtcDefinitions) {
            if (code != definition.code) continue;
            for (const auto& link : kDbDtcLinks) {
                if (link.variantId == variantId && link.dtcId == definition.id) {
                    trOut = definition.tr;
                    enOut = definition.en;
                    return true;
                }
            }
        }
    }
    for (const auto& definition : kDbDtcDefinitions) {
        if (code == definition.code && definition.tr[0] != '\0') {
            trOut = definition.tr;
            enOut = definition.en;
            return true;
        }
    }
    return false;
}

std::string DbDtcDescriptionJson(int variantId, const std::string& code) {
    std::ostringstream out;
    out << "{\"variantId\":" << variantId << ",\"code\":" << JsonString(code)
        << ",\"referenceOnly\":true,\"descriptions\":[";
    bool first=true;
    for(const auto& definition:kDbDtcDefinitions){
        if(code!=definition.code)continue;
        bool linked=(variantId==0);
        if(!linked){
            for(const auto& link:kDbDtcLinks)if(link.variantId==variantId&&link.dtcId==definition.id){linked=true;break;}
        }
        if(!linked)continue;
        if(!first)out<<',';first=false;
        out<<"{\"id\":"<<definition.id<<",\"tr\":"<<JsonString(definition.tr)<<",\"en\":"<<JsonString(definition.en)<<'}';
    }
    out<<"]}";
    return out.str();
}
