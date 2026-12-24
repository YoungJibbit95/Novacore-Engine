#include "workspaces/character/CharacterGrip.hpp"
#include "workspaces/character/CharacterPreview.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace novacore::editor {

void CharacterGrip::discover(const AssetBrowser& browser) {
    if (revision_ == browser.catalogRevision()) return;
    revision_ = browser.catalogRevision();
    suspend();
    profiles_.clear();
    firstPerson_=std::ranges::any_of(browser.records(),[](const auto& item) {
        return std::ranges::find(item.tags,"studio_fpv")!=item.tags.end();
    });
    working_ = {};
    error_.clear();
    libraryError_.clear();
    dirty_ = false;
    const auto directory = browser.projectRoot() / "configs" / "characters";
    std::error_code ec;
    if (!std::filesystem::exists(directory, ec)) return;
    std::vector<std::filesystem::path> paths;
    for (std::filesystem::directory_iterator it(directory, ec), end; !ec && it != end; it.increment(ec)) {
        if (it->path().filename().string().ends_with(".grip.json") && it->is_regular_file(ec))
            paths.push_back(it->path());
    }
    if (ec) { libraryError_ = "Cannot read weapon grip profiles: " + ec.message(); return; }
    std::ranges::sort(paths);
    for (const auto& path : paths) {
        if (path.filename().string().starts_with("studio_fps_")!=firstPerson_) continue;
        animation::GripProfile profile;
        if (const auto error = animation::loadGripProfile(path, profile)) {
            libraryError_ = path.filename().string() + ": " + *error;
            continue;
        }
        profiles_.push_back({path, std::move(profile)});
    }
    if (!profiles_.empty()) select(0);
}

void CharacterGrip::select(std::size_t index) {
    suspend();
    selected_ = index;
    working_ = profiles_[index].saved;
    error_.clear();
    dirty_ = false;
}

std::string_view CharacterGrip::preferredCharacter() const { return working_.characterAsset; }

void CharacterGrip::suspend() {
    if (handle_.isValid()) renderer_.releaseMeshResource(handle_);
    handle_ = {};
    markers_.clear();
    attempted_ = false;
}

void CharacterGrip::prepare(const AssetBrowser& browser, std::string_view character) {
    if (profiles_.empty() || working_.characterAsset != character || attempted_) return;
    attempted_ = true;
    assets::GltfMeshData data;
    PreviewBounds bounds;
    if (const auto error = browser.loadStaticPreview(working_.weaponAsset, data, bounds)) {
        error_ = *error;
        return;
    }
    for (const auto& marker : data.nodeMarkers) {
        if (marker.name.starts_with("socket_")) markers_.push_back(marker);
    }
    handle_ = renderer_.registerMeshResource("studio-attachment:" + working_.weaponAsset, data);
    if (!handle_.isValid()) error_ = "Renderer rejected the equipped weapon mesh";
}

std::optional<render::RenderMesh3D> CharacterGrip::draw(const CharacterPreview& character) const {
    if (!handle_.isValid() || character.id() != working_.characterAsset || !character.drawable()) return {};
    const auto& rig = *character.animationAsset();
    animation::Mat4 hand;
    if (!animation::evaluateSocket(rig.skeleton, character.globalPose(), working_.handJoint, hand)) {
        const auto joint = animation::findJoint(rig.skeleton, working_.handJoint);
        if (!joint || *joint >= character.globalPose().joints.size()) return {};
        hand = character.globalPose().joints[*joint];
    }
    std::optional<animation::Mat4> pose;
    if (firstPerson_) {
        // A ready rig stores a chest mount in model space. The gameplay
        // attachment uses this bone, not the observer's right-hand socket.
        animation::GripProfile rest;
        rest.translation={-.013F,-.067F,.040F};
        rest.rotationDegrees={4.5F,3.F,0.F};
        pose=animation::multiply(animation::multiply(hand,animation::gripCorrection(rest)),
                                  animation::gripCorrection(working_));
    } else {
        const auto marker = std::ranges::find(markers_, working_.weaponSocket, &assets::GltfNodeMarker::name);
        if (marker == markers_.end()) return {};
        animation::Mat4 weaponMarker;
        const auto up = marker->worldUp, forward = marker->worldForward, position = marker->worldPosition;
        const math::Vec3 right{up.y*forward.z-up.z*forward.y,up.z*forward.x-up.x*forward.z,up.x*forward.y-up.y*forward.x};
        weaponMarker.values = {right.x,up.x,forward.x,position.x, right.y,up.y,forward.y,position.y,
                               right.z,up.z,forward.z,position.z, 0,0,0,1};
        const bool corrected = working_.clip.empty() || (character.clip() >= 0 &&
            rig.clips[static_cast<std::size_t>(character.clip())].name == working_.clip);
        const animation::GripProfile neutral;
        pose = animation::gripAttachmentPose(hand, weaponMarker, corrected ? working_ : neutral);
    }
    if (!pose) return {};
    constexpr float degrees = 180.0F/std::numbers::pi_v<float>;
    const auto& m = *pose;
    render::RenderMesh3D mesh;
    mesh.mesh = handle_;
    mesh.assetId = working_.weaponAsset;
    mesh.position = animation::matrixTranslation(m);
    mesh.pitchDegrees = std::asin(std::clamp(-m.at(1,2),-1.0F,1.0F))*degrees;
    if (std::abs(m.at(1,2)) < 0.999999F) {
        mesh.yawDegrees = std::atan2(m.at(0,2),m.at(2,2))*degrees;
        mesh.rollDegrees = std::atan2(m.at(1,0),m.at(1,1))*degrees;
    } else mesh.yawDegrees = std::atan2(-m.at(2,0),m.at(0,0))*degrees;
    mesh.color = {1,1,1,1};
    return mesh;
}
}
