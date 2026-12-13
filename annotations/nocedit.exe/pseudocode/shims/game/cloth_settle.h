#pragma once

// =============================================================================
// CLOTH SETTLE — cloth that comes to rest against the body
// =============================================================================
//
// Gated by NOCTURNE_AUTHENTIC_CLOTH, which carries the reasoning. Reached from
// CCloth::process, CCloth::applyConstraints, CCloth::step, CCloth::render
// and CCharacter::applyGestureLookAt.

#ifdef __cplusplus
extern "C" {
#endif

struct CClothList;
struct CDeformableModelInstance;
struct CVector3f;
struct CCloth;
struct SClothBone;
struct SClothVertex;

// Puts `vertex` on the surface of each bone of `cloth` it is inside, straight
// out from the bone's axis, and adds the push to its speed as the springs add
// theirs.
void nocturne_cloth_collide_with_bones(struct CCloth *cloth, struct SClothVertex *vertex);

// Where on `bone`'s surface the point `local`, in the bone's own frame (its
// axis along z, from 0 to child_distance), is pushed out to: along its own
// line from the axis. Returns 0, and leaves `surface` alone, when the point is
// not inside.
int nocturne_cloth_push_out_of_bone(const struct SClothBone *bone, const struct CVector3f *local,
                                    struct CVector3f *surface);

// As CCloth::process, but steps `cloth` a steady 30 times a second whatever the
// frame rate, catching up on `delta_time` and carrying what is left to the next
// call, then puts its model between its last two steps by that leftover, with
// its pinned vertices where `model` now is.
void nocturne_cloth_process(struct CCloth *cloth, struct CVector3f *position,
                            struct CVector3f *euler, float delta_time, float floor_y,
                            struct CDeformableModelInstance *model);

// Takes `position` and `euler` as where each piece of a character's cloth now
// is, without swinging it there.
void nocturne_cloth_list_follow(struct CClothList *list, struct CVector3f *position,
                                struct CVector3f *euler);

// Puts each free vertex of `cloth` that is a little way inside the body of
// `model` just outside it, and stops it moving further in. Only the body's
// triangles on the bones the cloth collides with count, so a blade or a hand
// held in front of the cloth is not a surface it is pushed off. A vertex
// further in is left to the bones: pushing it out to the nearest surface could
// put it on the wrong side of the body.
void nocturne_cloth_push_out_of_body(struct CCloth *cloth, struct CDeformableModelInstance *model);

// Moves the depth of the first `count` vertices the renderer has just
// projected a little toward the viewer, where they are drawn, without moving
// them on screen. Cloth that lies on the body wins where the two touch instead
// of the body showing through it.
void nocturne_cloth_draw_nearer(int count);

#ifdef __cplusplus
}
#endif
