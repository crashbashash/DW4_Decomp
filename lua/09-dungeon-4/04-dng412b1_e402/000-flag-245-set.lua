-- gbox17.lua
-- When box group 17 of this dungeon block is finished, sets flag 245. The stage's start places the group only while
-- this flag is off, so this box, once opened, does not stand there again on a later visit.
be:FLGset(245, 1)
