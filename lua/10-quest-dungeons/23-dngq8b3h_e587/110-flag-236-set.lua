-- gbox28.lua
-- Runs when box group 28 (GBOX-H28) is finished and sets flag 236. The stage's start puts out this group only while
-- the flag is off, so this box does not stand there again when the party comes back.
be:FLGset(236, 1)
