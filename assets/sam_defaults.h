// Line-by-line repair of a player's damaged .sam file. The clean original is always the player's own: the verified
// copy the importer keeps from their disc or install (importer.h KeepOriginal). No original file's content is built in.
#pragma once

#include "sam_check.h"
#include <cstddef>
#include <string>
#include <vector>

namespace tpw::assets {

struct SamRepairResult {
    bool repaired = false;
    size_t kept = 0;       // readable player statements, including ones after damage
    size_t discarded = 0;  // unreadable lines or map blocks
};

// A readable file is returned byte for byte (no original needed). Otherwise start with the player's original,
// then retain every readable player statement in its original order.
// The game assigns the later value, so readable edits win, including multi-field
// statements and duplicate keys. Missing or unreadable keys keep the original's.
// Requires the game's registered description table. Failure leaves out untouched; a damaged file with an empty or
// unreadable original fails too (nothing to repair it from).
// Call only for a present imported file, never to supply a missing disc/file.
bool RepairSam(const std::vector<SamRow>& table, const std::string& original,
               const std::string& player, std::string& out, SamRepairResult& result, std::string& error);

}  // namespace tpw::assets
