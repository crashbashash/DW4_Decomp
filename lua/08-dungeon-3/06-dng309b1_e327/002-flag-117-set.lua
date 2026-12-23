-- gbox05.lua
-- Runs when box group 5 (GBOX-05) is finished and sets flag 117. start.lua puts this box out only while the flag is
-- off, so it does not stand there again when the stage is loaded anew.
be:FLGset(117, 1)
