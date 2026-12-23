-- gbox07.lua
-- When box group 7 (GBOX-07) is finished, sets flag 199. The stage's start.lua puts this group out only while the
-- flag is off, so this box is not there again when the stage is next loaded.
be:FLGset(199, 1)
