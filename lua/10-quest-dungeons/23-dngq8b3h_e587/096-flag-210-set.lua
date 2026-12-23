-- gbox02.lua
-- Runs when box group 2 is finished and sets flag 210. start.lua puts this group (GBOX-H02) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(210, 1)
