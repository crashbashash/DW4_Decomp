-- gbox06.lua
-- When box group 6 of this dungeon block is finished, sets flag 234. The stage's start places the group only while
-- this flag is off, so this box, once opened, does not stand there again on a later visit.
be:FLGset(234, 1)
