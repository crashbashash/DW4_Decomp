-- gbox08.lua
-- When box group 8 (GBOX-08) is finished, sets flag 200. The stage's start.lua puts this group out only while the
-- flag is off, so this box is not there again when the stage is next loaded.
be:FLGset(200, 1)
