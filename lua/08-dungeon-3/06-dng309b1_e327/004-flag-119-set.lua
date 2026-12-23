-- gbox07.lua
-- Runs when box group 7 (GBOX-07) is finished and sets flag 119. start.lua puts this box out only while the flag is
-- off, so it does not stand there again when the stage is loaded anew.
be:FLGset(119, 1)
