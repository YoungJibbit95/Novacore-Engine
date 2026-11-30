#include "novacore/assets/GltfAnimationBridge.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace novacore::assets {

namespace {

[[nodiscard]] animation::Transform toTransform(const GltfNodeTransform& source) {
    return animation::Transform{source.translation, source.rotation, source.scale};
}

[[nodiscard]] animation::Mat4 toAnimationMatrix(const GltfMatrix4& source) {
    animation::Mat4 result{};
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t column = 0; column < 4; ++column) {
            result.at(row, column) = source.values[(column * 4U) + row];
        }
    }
    return result;
}

[[nodiscard]] animation::InterpolationMode toInterpolation(GltfAnimationInterpolation interpolation) {
    return interpolation == GltfAnimationInterpolation::Step
        ? animation::InterpolationMode::Step
        : animation::InterpolationMode::Linear;
}

[[nodiscard]] std::string lowercase(std::string_view value) {
    std::string result(value);
    std::ranges::transform(result, result.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return result;
}

[[nodiscard]] float lengthSquared(math::Vec3 value) {
    return (value.x * value.x) + (value.y * value.y) + (value.z * value.z);
}

[[nodiscard]] math::Vec3 normalized(math::Vec3 value, math::Vec3 fallback) {
    const float squared = lengthSquared(value);
    if (!std::isfinite(squared) || squared <= 0.0000001F) {
        return fallback;
    }
    const float inverseLength = 1.0F / std::sqrt(squared);
    return value * inverseLength;
}

void appendValidation(
    GltfAnimationBridgeResult& result,
    const animation::ValidationResult& validation,
    std::string_view prefix) {
    for (const auto& issue : validation.issues) {
        std::string message;
        if (!prefix.empty()) {
            message.append(prefix);
            message.append(": ");
        }
        if (!issue.path.empty()) {
            message.append(issue.path);
            message.append(": ");
        }
        message.append(issue.message);
        if (issue.severity == animation::ValidationSeverity::Error) {
            result.errors.push_back(std::move(message));
        } else {
            result.warnings.push_back(std::move(message));
        }
    }
}

[[nodiscard]] animation::JointTrack& trackForJoint(
    animation::AnimationClip& clip,
    animation::JointIndex joint) {
    const auto existing = std::ranges::find_if(
        clip.tracks,
        [joint](const animation::JointTrack& track) {
            return track.joint == joint;
        });
    if (existing != clip.tracks.end()) {
        return *existing;
    }
    clip.tracks.push_back(animation::JointTrack{joint});
    return clip.tracks.back();
}

void importChannel(
    const GltfAnimationChannelData& source,
    animation::JointTrack& target,
    GltfAnimationBridgeResult& result,
    std::string_view clipName) {
    const auto interpolation = toInterpolation(source.interpolation);
    if (source.interpolation == GltfAnimationInterpolation::CubicSpline) {
        result.warnings.push_back(
            "Animation clip '" + std::string(clipName) +
            "' uses cubic-spline interpolation; runtime currently samples its values linearly");
    }

    switch (source.targetPath) {
    case GltfAnimationTargetPath::Translation:
        target.translation.interpolation = interpolation;
        target.translation.keys.clear();
        target.translation.keys.reserve(source.vectorKeyframes.size());
        for (const auto& key : source.vectorKeyframes) {
            target.translation.keys.push_back(animation::Vec3Key{key.timeSeconds, key.value});
        }
        break;
    case GltfAnimationTargetPath::Rotation:
        target.rotation.interpolation = interpolation;
        target.rotation.keys.clear();
        target.rotation.keys.reserve(source.rotationKeyframes.size());
        for (const auto& key : source.rotationKeyframes) {
            target.rotation.keys.push_back(animation::QuatKey{key.timeSeconds, key.value});
        }
        break;
    case GltfAnimationTargetPath::Scale:
        target.scale.interpolation = interpolation;
        target.scale.keys.clear();
        target.scale.keys.reserve(source.vectorKeyframes.size());
        for (const auto& key : source.vectorKeyframes) {
            target.scale.keys.push_back(animation::Vec3Key{key.timeSeconds, key.value});
        }
        break;
    }
}

} // namespace

const animation::AnimationClip* GltfAnimationAsset::findClip(std::string_view name) const {
    const auto found = std::ranges::find_if(
        clips,
        [name](const animation::AnimationClip& clip) {
            return clip.name == name;
        });
    return found == clips.end() ? nullptr : &*found;
}

GltfAnimationBridgeResult buildGltfAnimationAsset(
    const GltfAnimationData& source,
    std::size_t skinIndex,
    GltfAnimationAsset& outAsset) {
    outAsset = {};
    GltfAnimationBridgeResult result{};
    if (skinIndex >= source.skins.size()) {
        result.errors.push_back("Requested glTF skin index is out of range");
        return result;
    }

    const auto& skin = source.skins[skinIndex];
    if (skin.joints.empty()) {
        result.errors.push_back("Requested glTF skin has no joints");
        return result;
    }

    outAsset.sourcePath = source.path;
    outAsset.skinIndex = skin.skinIndex;
    outAsset.skeleton.name = skin.name.empty()
        ? "gltf_skin_" + std::to_string(skin.skinIndex)
        : skin.name;
    std::unordered_map<std::size_t, const GltfNodeData*> nodeByIndex;
    for (const auto& node : source.nodes) {
        if (!nodeByIndex.emplace(node.nodeIndex, &node).second) {
            result.errors.push_back("Duplicate glTF node index " + std::to_string(node.nodeIndex));
        }
    }
    // Cross-check the public hierarchy too: callers can construct animation data
    // directly rather than going through the glTF parser's parent validation.
    std::unordered_map<std::size_t, std::size_t> parentByChild;
    for (const auto& node : source.nodes) {
        if (node.parentNodeIndex < -1 || (node.parentNodeIndex >= 0 &&
            !nodeByIndex.contains(static_cast<std::size_t>(node.parentNodeIndex)))) {
            result.errors.push_back("Invalid parent of glTF node '" + node.name + "'");
        }
        for (const auto child : node.children) {
            const auto found = nodeByIndex.find(child);
            if (found == nodeByIndex.end() || !parentByChild.emplace(child, node.nodeIndex).second ||
                found->second->parentNodeIndex != static_cast<int>(node.nodeIndex)) {
                result.errors.push_back("Ambiguous or inconsistent parent of glTF child node " + std::to_string(child));
            }
        }
    }
    if (!result.ok()) {
        return result;
    }

    // Keep skin palette slots first and unchanged. Non-deforming ancestor nodes
    // follow them as ordinary pose joints, preserving TRS products (including
    // animated intermediates) without lossy matrix decomposition or a new API.
    std::unordered_map<std::size_t, animation::JointIndex> jointByNode;
    for (std::size_t index = 0; index < skin.joints.size(); ++index) {
        const auto node = skin.joints[index].nodeIndex;
        if (!nodeByIndex.contains(node) || !jointByNode.emplace(node, static_cast<animation::JointIndex>(index)).second) {
            result.errors.push_back("Missing or duplicate glTF skin joint node " + std::to_string(node));
        }
        outAsset.jointNodeIndices.push_back(node);
    }
    if (!result.ok()) {
        return result;
    }
    const auto includeAncestors = [&](std::size_t start) {
        std::unordered_set<std::size_t> visited;
        auto cursor = start;
        for (;;) {
            if (!visited.insert(cursor).second) {
                result.errors.push_back("Cycle in glTF ancestry of node " + std::to_string(start));
                return;
            }
            if (!jointByNode.contains(cursor)) {
                jointByNode.emplace(cursor, static_cast<animation::JointIndex>(outAsset.jointNodeIndices.size()));
                outAsset.jointNodeIndices.push_back(cursor);
            }
            const auto parent = nodeByIndex.at(cursor)->parentNodeIndex;
            if (parent < 0) {
                return;
            }
            cursor = static_cast<std::size_t>(parent);
        }
    };
    for (const auto& joint : skin.joints) {
        includeAncestors(joint.nodeIndex);
    }
    std::unordered_set<std::size_t> animatedNodes;
    for (const auto& clip : source.animations) {
        for (const auto& channel : clip.channels) {
            animatedNodes.insert(channel.targetNodeIndex);
        }
    }
    std::vector<const GltfNodeData*> sockets;
    for (const auto& node : source.nodes) {
        if (!lowercase(node.name).starts_with("socket_")) {
            continue;
        }
        auto cursor = node.nodeIndex;
        std::unordered_set<std::size_t> visited;
        bool attached = false;
        for (;;) {
            if (!visited.insert(cursor).second) {
                result.errors.push_back("Cycle in glTF socket ancestry of '" + node.name + "'");
                break;
            }
            const auto joint = jointByNode.find(cursor);
            if (joint != jointByNode.end() && joint->second < skin.joints.size()) {
                attached = true;
                break;
            }
            const auto parent = nodeByIndex.at(cursor)->parentNodeIndex;
            if (parent < 0) {
                break;
            }
            cursor = static_cast<std::size_t>(parent);
        }
        if (!attached) {
            result.warnings.push_back("Socket '" + node.name + "' has no ancestor joint in the selected skin; not bound by name");
            continue;
        }
        sockets.push_back(&node);
        // A directly animated socket is represented in the pose itself. Static
        // sockets retain their authored local TRS on animation::Socket.
        if (animatedNodes.contains(node.nodeIndex) || jointByNode.contains(node.nodeIndex)) {
            includeAncestors(node.nodeIndex);
        } else {
            includeAncestors(static_cast<std::size_t>(node.parentNodeIndex));
        }
    }
    if (!result.ok()) {
        return result;
    }
    std::unordered_set<std::string> jointNames;
    for (const auto& joint : skin.joints) {
        jointNames.insert(joint.name);
    }
    for (std::size_t index = 0; index < outAsset.jointNodeIndices.size(); ++index) {
        const auto& node = *nodeByIndex.at(outAsset.jointNodeIndices[index]);
        std::string name = index < skin.joints.size() ? skin.joints[index].name : "gltf_node_" + std::to_string(node.nodeIndex);
        if (index >= skin.joints.size()) {
            while (jointNames.contains(name)) {
                name += '_';
            }
            jointNames.insert(name);
        }
        outAsset.skeleton.joints.push_back(animation::Joint{
            name.empty() ? "joint_" + std::to_string(index) : name,
            node.parentNodeIndex < 0 ? -1 : static_cast<int>(jointByNode.at(static_cast<std::size_t>(node.parentNodeIndex))),
            toTransform(node.localTransform),
        });
        outAsset.inverseBindMatrices.push_back(index < skin.joints.size()
            ? toAnimationMatrix(skin.joints[index].inverseBindMatrix) : animation::Mat4{});
    }
    for (const auto* node : sockets) {
        const auto poseNode = jointByNode.find(node->nodeIndex);
        outAsset.skeleton.sockets.push_back(animation::Socket{
            node->name,
            poseNode != jointByNode.end() ? poseNode->second : jointByNode.at(static_cast<std::size_t>(node->parentNodeIndex)),
            poseNode != jointByNode.end() ? animation::Transform{} : toTransform(node->localTransform),
        });
    }

    appendValidation(result, animation::validateSkeleton(outAsset.skeleton), "skeleton");
    if (!result.errors.empty()) {
        return result;
    }

    outAsset.clips.reserve(source.animations.size());
    for (const auto& sourceClip : source.animations) {
        animation::AnimationClip clip{};
        clip.name = sourceClip.name.empty()
            ? "animation_" + std::to_string(sourceClip.animationIndex)
            : sourceClip.name;
        clip.duration = sourceClip.durationSeconds;

        for (const auto& channel : sourceClip.channels) {
            const auto joint = jointByNode.find(channel.targetNodeIndex);
            if (joint == jointByNode.end()) {
                continue;
            }
            auto& track = trackForJoint(clip, joint->second);
            importChannel(channel, track, result, clip.name);
        }

        std::ranges::sort(
            clip.tracks,
            [](const animation::JointTrack& lhs, const animation::JointTrack& rhs) {
                return lhs.joint < rhs.joint;
            });
        const auto validation = animation::validateClip(clip, outAsset.skeleton);
        if (!validation.valid()) {
            for (const auto& issue : validation.issues) {
                result.warnings.push_back(
                    "Skipped clip '" + clip.name + "': " + issue.path + ": " + issue.message);
            }
            continue;
        }
        appendValidation(result, validation, "clip '" + clip.name + "'");
        outAsset.clips.push_back(std::move(clip));
    }

    if (outAsset.clips.empty() && !source.animations.empty()) {
        result.errors.push_back("No animation clip targets joints in the selected skin");
    }
    return result;
}

GltfAnimationBridgeResult buildGltfSkinPalette(
    const GltfAnimationAsset& animationAsset,
    const animation::GlobalPose& pose,
    std::vector<animation::Mat4>& palette) {
    GltfAnimationBridgeResult result{};
    if (animationAsset.inverseBindMatrices.size() != animationAsset.skeleton.joints.size() ||
        pose.joints.size() != animationAsset.skeleton.joints.size()) {
        palette.clear();
        result.errors.push_back("Skinning pose, skeleton, and inverse-bind matrix counts do not match");
        return result;
    }

    palette.resize(animationAsset.skeleton.joints.size());
    for (std::size_t index = 0; index < palette.size(); ++index) {
        palette[index] = animation::multiply(pose.joints[index], animationAsset.inverseBindMatrices[index]);
    }
    return result;
}

GltfAnimationBridgeResult skinGltfMesh(
    const GltfMeshData& source,
    const GltfAnimationAsset& animationAsset,
    const animation::GlobalPose& pose,
    GltfMeshData& outMesh) {
    std::vector<animation::Mat4> palette;
    auto result = buildGltfSkinPalette(animationAsset, pose, palette);
    if (!result.ok()) return result;

    bool reusable = outMesh.primitives.size() == source.primitives.size();
    if (reusable) {
        for (std::size_t index = 0; index < source.primitives.size(); ++index) {
            if (outMesh.primitives[index].positions.size() != source.primitives[index].positions.size() ||
                outMesh.primitives[index].normals.size() != source.primitives[index].normals.size() ||
                outMesh.primitives[index].indices.size() != source.primitives[index].indices.size()) {
                reusable = false;
                break;
            }
        }
    }
    if (!reusable) {
        outMesh = source;
    }
    std::size_t skinnedPrimitiveCount = 0;
    for (std::size_t primitiveIndex = 0; primitiveIndex < outMesh.primitives.size(); ++primitiveIndex) {
        auto& primitive = outMesh.primitives[primitiveIndex];
        if (primitive.skinIndex < 0 ||
            static_cast<std::size_t>(primitive.skinIndex) != animationAsset.skinIndex) {
            continue;
        }
        if (primitive.joints.size() != primitive.positions.size() ||
            primitive.weights.size() != primitive.positions.size()) {
            result.errors.push_back(
                "Skinned primitive " + std::to_string(primitive.primitiveIndex) +
                " has incomplete JOINTS_0 or WEIGHTS_0 data");
            continue;
        }

        const auto& sourcePrimitive = source.primitives[primitiveIndex];
        for (std::size_t vertexIndex = 0; vertexIndex < primitive.positions.size(); ++vertexIndex) {
            const auto sourcePosition = sourcePrimitive.positions[vertexIndex];
            const auto sourceNormal = vertexIndex < sourcePrimitive.normals.size()
                ? sourcePrimitive.normals[vertexIndex]
                : math::Vec3{0.0F, 1.0F, 0.0F};
            math::Vec3 position{};
            math::Vec3 normal{};
            float weightSum = 0.0F;
            const auto* weights = primitive.weights[vertexIndex].data();
            const auto* joints = primitive.joints[vertexIndex].data();

            for (std::size_t influence = 0; influence < 4; ++influence) {
                const float weight = weights[influence];
                const auto joint = joints[influence];
                if (!std::isfinite(weight) || weight <= 0.0F) {
                    continue;
                }
                if (joint >= palette.size()) {
                    result.errors.push_back(
                        "Skinned primitive references joint " + std::to_string(joint) +
                        " outside the selected skin");
                    continue;
                }
                // Each row contributes one output component. Translation affects positions only.
                const auto* matrix = palette[joint].values.data();
                const auto accumulateRow = [&](const float* row, float& positionComponent, float& normalComponent) {
                    positionComponent += (row[0] * sourcePosition.x + row[1] * sourcePosition.y +
                        row[2] * sourcePosition.z + row[3]) * weight;
                    normalComponent += (row[0] * sourceNormal.x + row[1] * sourceNormal.y +
                        row[2] * sourceNormal.z) * weight;
                };
                accumulateRow(matrix, position.x, normal.x);
                accumulateRow(matrix + 4, position.y, normal.y);
                accumulateRow(matrix + 8, position.z, normal.z);
                weightSum += weight;
            }

            if (weightSum > 0.00001F) {
                primitive.positions[vertexIndex] = position * (1.0F / weightSum);
                if (vertexIndex < primitive.normals.size()) {
                    primitive.normals[vertexIndex] = normalized(normal, sourceNormal);
                }
            }
        }
        ++skinnedPrimitiveCount;
    }

    if (skinnedPrimitiveCount == 0) {
        result.errors.push_back("Mesh has no primitives bound to the selected glTF skin");
    }
    return result;
}

} // namespace novacore::assets
