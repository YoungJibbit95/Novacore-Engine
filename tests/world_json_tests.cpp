#include "novacore/world/WorldJson.hpp"

#include <cstdlib>
#include <iostream>
#include <limits>

using namespace novacore::world;
namespace {
int checks = 0;
void require(bool value, const char* message) {
    ++checks;
    if (!value) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
const std::string empty = R"({"schemaVersion":1,"id":"map","objects":[]})";
std::string box(std::string_view pos = "[0,1,2]") {
    return R"({"id":"box","name":"Wall","kind":"box","position":)" + std::string(pos) +
        R"(,"halfExtents":[1,2,3],"blocksMovement":true})";
}
std::string map(std::string_view objects) {
    return R"({"schemaVersion":1,"id":"map","objects":[)" + std::string(objects) + "]}";
}
}
int main() {
    WorldDocument doc{kWorldSchemaVersion, "room", {
        {"floor", "Floor \\\"A\"", {0, -0.25F, 0}, WorldBox{{3, 0.25F, 4}, true}},
        {"asset", "B\xC3\xBCro", {1.2345678F, 0, -2}, WorldAssetReference{"prop_table"}},
        {"spawn", "Spawn", {0, 0, 1}, WorldMarker{"spawn"}}
    }};
    std::string json, again;
    require(!serializeWorldJson(doc, json), "encode all variants");
    require(!serializeWorldJson(doc, again) && json == again, "deterministic encode");
    WorldDocument decoded;
    require(!deserializeWorldJson(json, decoded), "decode");
    require(decoded.id == doc.id && decoded.objects.size() == 3, "world identity");
    require(decoded.objects[0].id == "floor" && decoded.objects[0].name == doc.objects[0].name, "escaped name and ID");
    require(decoded.objects[1].position.x == doc.objects[1].position.x && decoded.objects[1].name == doc.objects[1].name, "float and UTF-8 fidelity");
    require(std::get<WorldAssetReference>(decoded.objects[1].data).assetId == "prop_table", "asset ID");
    require(std::get<WorldMarker>(decoded.objects[2].data).type == "spawn", "marker type");
    require(std::get<WorldBox>(decoded.objects[0].data).halfExtents.z == 4 && std::get<WorldBox>(decoded.objects[0].data).blocksMovement, "box fields");
    require(!serializeWorldJson(decoded, again) && again == json, "byte-identical round trip");
    require(!deserializeWorldJson(R"( {"objects":[],"id":"map","schemaVersion":1} )", decoded), "reordered fields");
    require(!deserializeWorldJson(map(R"({"id":"m","name":"\u00fc\ud83d\ude80","position":[0,0,0],"kind":"marker","markerType":"spawn"})"), decoded), "Unicode escapes");
    require(decoded.objects[0].name == "\xC3\xBC\xF0\x9F\x9A\x80", "surrogate pair decoded");
    require(!deserializeWorldJson(map(box()), decoded), "box read");
    const auto checkBad = [&](std::string_view text) {
        require(deserializeWorldJson(text, decoded).has_value(), "reject malformed document");
        require(decoded.id == "map" && decoded.objects.size() == 1 && decoded.objects[0].id == "box", "transactional load failure");
    };
    for (const auto* bad : {"", "[]", "{}", "null", R"({"schemaVersion":5,"id":"map","objects":[]})",
        R"({"schemaVersion":"1","id":"map","objects":[]})", R"({"schemaVersion":1,"id":"map","objects":[],"id":"other"})",
        R"({"schemaVersion":1,"id":"map","objects":[],"extra":{}})", R"({"schemaVersion":1,"id":"map","objects":{},})",
        R"({"schemaVersion":1,"id":"map","objects":[]}) trailing", R"({"schemaVersion":1,"id":"map","objects":[] ,})",
        R"({"schemaVersion":1,"id":"map","objects":[null]})", R"({"schemaVersion":1,"id":"map","objects":[[[[]]]]})"}) checkBad(bad);
    for (const auto* pos : {"[01,0,0]", "[1.,0,0]", "[1e,0,0]", "[1e99,0,0]", "[NaN,0,0]", "[\"1\",0,0]", "[1,2]", "[1,2,3,4]", "[10001,0,0]"}) checkBad(map(box(pos)));
    checkBad(map(box() + "," + box()));
    for (const auto* object : {
        R"({"id":"m","name":"\ud800","position":[0,0,0],"kind":"marker","markerType":"spawn"})",
        R"({"id":"m","name":"\udc00","position":[0,0,0],"kind":"marker","markerType":"spawn"})",
        R"({"id":"m","name":"\u0000","position":[0,0,0],"kind":"marker","markerType":"spawn"})",
        R"({"id":"m","name":"\x","position":[0,0,0],"kind":"marker","markerType":"spawn"})",
        R"({"id":"m","name":"x","position":[0,0,0],"kind":"marker","markerType":"spawn","assetId":"x"})",
        R"({"id":"m","name":"x","position":[0,0,0],"kind":"marker","markerType":"spawn","\u0069d":"m"})",
        R"({"id":"b","name":"x","position":[0,0,0],"kind":"box","halfExtents":[1,1,1],"blocksMovement":"true"})"}) checkBad(map(object));
    checkBad(map("{\"id\":\"m\",\"name\":\"" + std::string(257, 'x') + "\",\"position\":[0,0,0],\"kind\":\"marker\",\"markerType\":\"spawn\"}"));
    checkBad(map("{\"id\":\"m\",\"name\":\"\xC0\x80\",\"position\":[0,0,0],\"kind\":\"marker\",\"markerType\":\"spawn\"}"));
    checkBad(std::string(kWorldJsonByteLimit + 1, ' '));
    std::string tooMany = R"({"schemaVersion":1,"id":"map","objects":[)";
    for (std::size_t i = 0; i <= kWorldObjectLimit; ++i) {
        if (i) tooMany += ',';
        tooMany += "{\"id\":\"b" + std::to_string(i) + R"(","name":"B","position":[0,0,0],"kind":"marker","markerType":"spawn"})";
    }
    tooMany += "]}";
    checkBad(tooMany);
    auto invalid = doc; invalid.objects[0].name = "\xFF";
    again = "unchanged";
    require(serializeWorldJson(invalid, again).has_value() && again == "unchanged", "reject invalid UTF-8 on save");
    invalid = doc; invalid.objects[0].position.x = std::numeric_limits<float>::infinity();
    require(serializeWorldJson(invalid, again).has_value() && again == "unchanged", "reject invalid geometry on save");
    require(!deserializeWorldJson(empty, decoded) && decoded.objects.empty(), "empty document");
    const auto version1=json;
    WorldDocument version2=doc;
    version2.schemaVersion=kWorldMeshSchemaVersion;
    version2.objects.push_back({"static-mesh","Static mesh",{1,2,3},WorldMeshInstance{"prop_table",{10,45,-20},{1,2,0.5F}}});
    require(!serializeWorldJson(version2,json),"serialize version 2");
    require(!deserializeWorldJson(json,decoded)&&decoded.schemaVersion==2,"deserialize version 2");
    const auto& instance=std::get<WorldMeshInstance>(decoded.objects.back().data);
    require(instance.assetId=="prop_table"&&instance.rotationDegrees.y==45&&instance.scale.z==0.5F,"mesh TRS fidelity");
    require(!serializeWorldJson(decoded,again)&&again==json,"version 2 deterministic");
    auto withCollision=version2;
    withCollision.schemaVersion=kWorldMeshCollisionSchemaVersion;
    for (bool blocking : {false,true}) {
        std::get<WorldMeshInstance>(withCollision.objects.back().data).blocksMovement=blocking;
        std::string encoded;
        WorldDocument roundtrip;
        require(!serializeWorldJson(withCollision,encoded)&&!deserializeWorldJson(encoded,roundtrip)&&
            std::get<WorldMeshInstance>(roundtrip.objects.back().data).blocksMovement==blocking,"mesh collision overrides round trip");
    }
    auto invalidVersion=json; invalidVersion.replace(invalidVersion.find("\"schemaVersion\":2"),17,"\"schemaVersion\":1");
    require(deserializeWorldJson(invalidVersion,decoded).has_value()&&decoded.schemaVersion==2,"reject mesh in schema 1 transactionally");
    require(deserializeWorldJson(R"({"schemaVersion":2,"id":"map","objects":[{"id":"a","name":"A","position":[0,0,0],"kind":"mesh","assetId":"prop","rotationDegrees":[0,0,0]}]})",decoded).has_value(),"missing scale rejected");
    require(deserializeWorldJson(R"({"schemaVersion":2,"id":"map","objects":[{"id":"a","name":"A","position":[0,0,0],"kind":"mesh","assetId":"prop","rotationDegrees":[0,0,0],"scale":[1,1,1],"blocksMovement":true}]})",decoded).has_value(),"unsupported mesh blocking rejected");
    require(!deserializeWorldJson(version1,decoded)&&decoded.schemaVersion==1&&
        !serializeWorldJson(decoded,again)&&again==version1,"legacy exact byte round-trip preserved");
    auto surfaced = version2;
    surfaced.schemaVersion = kWorldSurfaceSchemaVersion;
    surfaced.objects.front().textureAssetId = "tex_wall";
    surfaced.objects.front().textureTiling = 4;
    surfaced.objects.back().textureAssetId = "tex_trim";
    require(!serializeWorldJson(surfaced,json) && !deserializeWorldJson(json,decoded) &&
            decoded.objects.front().textureAssetId == "tex_wall" && decoded.objects.front().textureTiling == 4 &&
            decoded.objects.back().textureAssetId == "tex_trim" && decoded.objects.back().textureTiling == 1,
            "surface overrides round-trip for boxes and meshes");
    require(!serializeWorldJson(decoded,again) && again==json, "deterministic schema 3");
    auto older = json;
    older.replace(older.find("\"schemaVersion\":3"),17,"\"schemaVersion\":2");
    require(deserializeWorldJson(older,decoded).has_value() && decoded.schemaVersion==3,
            "legacy schema rejects new surface fields transactionally");
    for (const float invalidTiling : {0.0F, 65.0F, std::numeric_limits<float>::quiet_NaN()}) {
        auto wrong = surfaced;
        wrong.objects.front().textureTiling = invalidTiling;
        require(serializeWorldJson(wrong,again).has_value(), "reject out-of-range or non-finite UV tiling");
    }
    auto wrong = surfaced;
    wrong.objects.front().textureAssetId.clear();
    require(serializeWorldJson(wrong,again).has_value(), "tiling needs a surface texture");
    wrong = surfaced;
    wrong.objects[2].textureAssetId = "tex_wall";
    require(serializeWorldJson(wrong,again).has_value(), "markers cannot carry a surface");
    wrong = surfaced;
    wrong.objects.front().textureAssetId = "../private";
    require(serializeWorldJson(wrong,again).has_value(), "world surface stores a catalog ID");
    std::cout << "World JSON: " << checks << " checks passed\n";
}
