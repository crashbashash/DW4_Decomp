-- gbox09.lua
-- When box group 9 of this dungeon block is finished, sets flag 237. The stage's start places the group only while
-- this flag is off, so this box, once opened, does not stand there again on a later visit.
be:FLGset(237, 1)
