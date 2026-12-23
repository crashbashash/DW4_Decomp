-- gbox02.lua
-- Runs when box group 2 (GBOX-V02) is finished and sets flag 109. start.lua puts this box into the stage only while
-- the flag is off, so the box does not stand there again when the stage is loaded again.
be:FLGset(109, 1)
