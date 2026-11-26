/* Design: docs/design/app-framework.md */
#include "ink_scene.hpp"

#include <algorithm>

namespace ink {
namespace {

/* Set one entry to `scene_id` and a copy of `state`; a nullptr `state` zeroes the state bytes. */
void entry_write(SceneEntry &entry, uint8_t scene_id, const uint8_t *state) noexcept {
    entry.scene_id = scene_id;
    if (state != nullptr) {
        std::copy_n(state, kSceneStateBytes, entry.state.begin());
    } else {
        entry.state.fill(0);
    }
}

/* True when the snapshot depth is 1..kSceneStackMax and every scene id of the used entries is below scene_count. */
bool snapshot_valid(const SceneSnapshot &snapshot, uint8_t scene_count) noexcept {
    if (snapshot.depth < 1 || snapshot.depth > kSceneStackMax) { return false; }
    for (uint8_t i = 0; i < snapshot.depth; i++) {
        if (snapshot.entries[i].scene_id >= scene_count) { return false; }
    }
    return true;
}

} // namespace

void SceneStack::init(uint8_t root_id) noexcept {
    entries_ = {}; /* unused entries are zero, so a saved snapshot has no stale bytes */
    depth_   = 1;
    entry_write(entries_[0], root_id, nullptr);
}

SceneError SceneStack::push(uint8_t scene_id, const uint8_t *state) noexcept {
    if (depth_ >= kSceneStackMax) { return SceneError::Full; }
    entry_write(entries_[depth_], scene_id, state);
    depth_++;
    return SceneError::Ok;
}

SceneError SceneStack::pop() noexcept {
    if (depth_ <= 1) { return SceneError::Empty; }
    depth_--;
    return SceneError::Ok;
}

SceneError SceneStack::replace(uint8_t scene_id, const uint8_t *state) noexcept {
    SceneEntry *entry = top();
    if (entry == nullptr) { return SceneError::Uninitialized; }
    entry_write(*entry, scene_id, state);
    return SceneError::Ok;
}

void SceneStack::reset() noexcept {
    depth_ = 1;
}

SceneEntry *SceneStack::top() noexcept {
    if (depth_ == 0) { return nullptr; }
    return &entries_[depth_ - 1];
}

SceneEntry *SceneStack::at(uint8_t index) noexcept {
    if (index >= depth_) { return nullptr; }
    return &entries_[index];
}

const SceneEntry *SceneStack::at(uint8_t index) const noexcept {
    if (index >= depth_) { return nullptr; }
    return &entries_[index];
}

SceneSnapshot SceneStack::save() const noexcept {
    SceneSnapshot snapshot{}; /* unused entries are zero, so the bytes depend only on the used entries */
    snapshot.depth = depth_;
    for (uint8_t i = 0; i < depth_ && i < kSceneStackMax; i++) { snapshot.entries[i] = entries_[i]; }
    return snapshot;
}

SceneError SceneStack::restore(const SceneSnapshot &snapshot, uint8_t scene_count) noexcept {
    if (!snapshot_valid(snapshot, scene_count)) { return SceneError::Snapshot; }
    depth_ = snapshot.depth;
    for (uint8_t i = 0; i < snapshot.depth; i++) { entries_[i] = snapshot.entries[i]; }
    return SceneError::Ok;
}

} // namespace ink
