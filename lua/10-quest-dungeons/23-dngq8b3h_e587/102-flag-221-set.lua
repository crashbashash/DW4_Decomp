-- gbox13.lua
-- Runs when box group 13 is finished and sets flag 221. start.lua puts this group (GBOX-H13) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(221, 1)
