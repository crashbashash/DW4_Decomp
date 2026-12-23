-- gbox01.lua
-- Runs when box group 1 (GBOX-01) is finished, and sets flag 113. The start script puts this box out only while the
-- flag is off, so it does not stand there again when the stage is loaded later.
be:FLGset(113, 1)
