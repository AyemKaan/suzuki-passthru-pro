// SPDX-License-Identifier: GPL-3.0-only
// Suzuki PassThru Pro (J2534 Diagnostic Suite)
// Copyright (C) 2026 Ayem Kaan Yildirim <https://kaanyildirim.com>
// Repository: https://github.com/AyemKaan/suzuki-passthru-pro
// Licensed under the GNU General Public License v3.0 (see LICENSE).
// Additional Term (GPL-3.0 Section 7(b)): Author attributions and Appropriate Legal Notices (Ayem Kaan Yildirim, kaanyildirim.com, repository URL) must be preserved in source and UI.

#pragma once
#include <array>
#if __has_include("suzuki_models.generated.h")
#define SUZUKI_HAS_GENERATED_MODELS 1
#include "suzuki_models.generated.h"
#else
#define SUZUKI_HAS_GENERATED_MODELS 0
struct DbModelRecord { int id, baseId; const char* cid; const char* partNumber; const char* detail; };
static const std::array<DbModelRecord, 0> kDbModels{};
#endif

std::string MatchDbModelsJson(int baseId, const std::string& cid, const std::string& partNumber) {
    std::vector<const DbModelRecord*> matches;
    int best = -1;
    if (!cid.empty() || !partNumber.empty()) {
        for (const auto& model : kDbModels) {
            if (model.baseId != baseId) continue;
            std::string keyCid = model.cid, keyPart = model.partNumber;
            if ((!keyCid.empty() && keyCid != cid) || (!keyPart.empty() && keyPart != partNumber)) continue;
            int rank = (keyCid.empty() ? 0 : 2) + (keyPart.empty() ? 0 : 1);
            if (rank < best) continue;
            if (rank > best) { matches.clear(); best = rank; }
            matches.push_back(&model);
        }
    }
    std::ostringstream out;
    out << "{\"vehicleVerified\":false,\"genericFallback\":" << (best <= 0 ? "true" : "false") << ",\"models\":[";
    bool first = true;
    for (const auto* model : matches) {
        if (!first) out << ',';
        first = false;
        out << model->detail;
    }
    out << "]}";
    return out.str();
}
