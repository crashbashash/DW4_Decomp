-- gbox01.lua
-- When box group 1 of this dungeon block is finished, sets flag 229. The stage's start places the group only while
-- this flag is off, so this box, once opened, does not stand there again on a later visit.
be:FLGset(229, 1)
