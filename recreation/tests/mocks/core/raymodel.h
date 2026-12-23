#pragma once

#include "tests/mocks/core/deformablemodelfixture.h"

#include <format>
#include <string>
#include <string_view>

namespace nocturne::core {

// A keyframed model's square from x 0 to 4 and y 0 to 4 at z 2, facing up along z.
constexpr const char *kSquareModel = "/\n5\n;\n4,1,0,0,1\n;\n1\n;\n"
                                     "0,0,512\n1024,0,512\n1024,1024,512\n0,1024,512\n"
                                     ";\n0,4, 0,0,0, 1,0,0, 2,0,0, 3,0,0\n";

// RAY.SKL: the bones root and child, child on root, both at the origin, unturned in the one frame
// of the motion stand.
inline std::string raySkeletonFile() {
    return "// version\n3\n// counts\n2,1\n// bones\n\"root\",-1\n\"child\",0\n// angles\n1,0,0,0\n"
           "1,0,0,0\n// roots\n0,0,0\n// canceled\n0,0,0\n// motion list version\n2\n// states\n1\n"
           "STAND\n// motions\n1\n// motion 0\n\"stand\",30,0,0,1\n// exit\n1,0,0\n// cmd\n0,0,0\n"
           "// back\n0,0\n// transitions\n0\n// signals\n0\n// markers\n0\n// origins\n0,0,0\n"
           "0,0,0\n";
}

// The vertices (0, 0), (0, 4) and (4, 0) at the z, a triangle met by rays going up along z. The
// first follows the root, the second the bone, and the third the root by a quarter and the bone by
// the rest.
inline std::string rayTriangleVertices(int z, int bone = 0) {
    return std::format("1\n0,1,0,0,{0}\n1\n{1},1,0,4,{0}\n2\n0,0.25,4,0,{0}\n{1},0.75,4,0,{0}\n", z,
                       bone);
}

// The triangle of the vertex and the two after it.
inline std::string rayFace(int first) {
    return std::format("0,{},0,0,{},0,0,{},0,0\n", first, first + 1, first + 2);
}

// Three levels of the parts Head and Body. The first has a triangle at z 1 and the last none; the
// second, the largest, which rays meet, has the head's at z 6, then the body's at z 8 and,
// following the child the most, z 4.
inline SDfmFile rayModelFile() {
    return {.counts = "3,1,1,2,2\n",
            .lods = "3,1,0,300,0\n9,3,0,200,0\n1,0,0,100,0\n",
            .skeleton = "RAY.SKL\n",
            .parts = "\"Head\", 0, 0\n1,0\n1,0\n0,0\n\"Body\", 1, 0\n0,0\n2,0\n0,0\n",
            .vertices = rayTriangleVertices(1) + rayTriangleVertices(6) + rayTriangleVertices(8) +
                        rayTriangleVertices(4, 1) + "1\n0,1,0,0,0\n",
            .tris = rayFace(0) + rayFace(0) + rayFace(3) + rayFace(6),
            .caps = "",
            .textures = "SKIN.RAW\n",
            .origins = "0,0,0\n0,0,0\n",
            .scale = "1,1,1\n",
            .bias = "0,0,0\n",
            .bone_parts = "0\n1\n"};
}

// The same skeleton's model of one level, of one triangle at z 1.
inline SDfmFile oneLevelRayModelFile() {
    SDfmFile file = rayModelFile();
    file.counts = "1,1,1,2,1\n";
    file.lods = "3,1,0,100,0\n";
    file.parts = "\"All\", 0, 0\n1,0\n";
    file.vertices = rayTriangleVertices(1);
    file.tris = rayFace(0);
    file.bone_parts = "0\n0\n";
    return file;
}

} // namespace nocturne::core
