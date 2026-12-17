#pragma once

// =============================================================================
// CLOTH SETTLE — cloth that comes to rest against the body
// =============================================================================
//
// Gated by NOCTURNE_AUTHENTIC_CLOTH, which carries the reasoning. Reached from
// CCloth::setup, CCloth::process, CCloth::applyConstraints, CCloth::step,
// CCloth::render, CClothList::render and CCharacter::applyGestureLookAt.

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

// `cloth` has just been put back in the shape it was made in: the next
// nocturne_cloth_process settles it before it is drawn.
void nocturne_cloth_set_up(struct CCloth *cloth);

// As CCloth::process, but steps `cloth` a steady 30 times a second whatever the
// frame rate, catching up on `delta_time` and carrying what is left to the next
// call, then puts its model between its last two steps by that leftover, with
// its pinned vertices where `model` now is. The time it was followed unseen is
// caught up on too. A cloth first seen since it was set up, followed unseen
// over half a second across more than one frame, or whose character has gone
// or turned further since its last step than anyone on foot can, is first
// stepped where the character stands until it has been still for half a
// second.
void nocturne_cloth_process(struct CCloth *cloth, struct CVector3f *position,
                            struct CVector3f *euler, float delta_time, float floor_y,
                            struct CDeformableModelInstance *model);

// Keeps `position` and `euler` as where each piece of a character's cloth is
// to go, `floor_y` as the floor below and `delta_time` as time it has not
// stepped, for when it next steps.
void nocturne_cloth_list_follow(struct CClothList *list, struct CVector3f *position,
                                struct CVector3f *euler, float delta_time, float floor_y);

// Each piece of cloth followed since it last stepped is stepped on to where
// it was followed to, on `model`, before it is drawn.
void nocturne_cloth_list_catch_up(struct CClothList *list,
                                  struct CDeformableModelInstance *model);

// Puts each free vertex of `cloth` that is a little way inside the body of
// `model` just outside it, and stops it moving further in. Only the body's
// triangles on the bones the cloth collides with count, so a blade or a hand
// held in front of the cloth is not a surface it is pushed off. A vertex
// further in is left to the bones: pushing it out to the nearest surface could
// put it on the wrong side of the body.
void nocturne_cloth_push_out_of_body(struct CCloth *cloth, struct CDeformableModelInstance *model);

// Moves the first `count` vertices the renderer has just projected a little
// toward the viewer along their lines of sight, where they are drawn, without
// moving them on screen or across a screen edge for the clipper. Cloth that lies on the body wins where the two touch instead
// of the body showing through it.
void nocturne_cloth_draw_nearer(int count);

#ifdef __cplusplus
}
#endif
