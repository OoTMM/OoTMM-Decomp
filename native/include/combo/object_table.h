/*
 * Objects shared by both games (see spec/gi_objects.inc), appended to each game's
 * object table: DEFINE_OBJECT(segment name, enum value).
 *
 * No include guard: like the games' own object_table.h, this is included several
 * times with different DEFINE_OBJECT definitions.
 */

DEFINE_OBJECT(object_gi_nutsmask, OBJECT_GI_NUTSMASK)
DEFINE_OBJECT(object_gi_melody, OBJECT_GI_MELODY)
DEFINE_OBJECT(object_gi_heart, OBJECT_GI_HEART)
DEFINE_OBJECT(object_gi_compass, OBJECT_GI_COMPASS)
DEFINE_OBJECT(object_gi_bosskey, OBJECT_GI_BOSSKEY)
