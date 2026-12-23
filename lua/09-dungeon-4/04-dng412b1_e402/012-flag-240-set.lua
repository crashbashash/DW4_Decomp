-- gbox12.lua
-- When box group 12 of this dungeon block is finished, sets flag 240. The stage's start places the group only while
-- this flag is off, so this box, once opened, does not stand there again on a later visit.
be:FLGset(240, 1)
