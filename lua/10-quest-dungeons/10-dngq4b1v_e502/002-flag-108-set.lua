-- gbox01.lua
-- Runs when box group 1 (GBOX-V01) is finished and sets flag 108. start.lua puts this box into the stage only while
-- the flag is off, so the box does not stand there again when the stage is loaded again.
be:FLGset(108, 1)
