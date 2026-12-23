-- gbox11.lua
-- Runs when box group 11 (GBOX-11) is finished and sets flag 123. start.lua puts this box out only while the flag is
-- off, so it does not stand there again when the stage is loaded anew.
be:FLGset(123, 1)
