-- gbox01.lua
-- When box group 1 (GBOX-E01) is finished, sets flag 131. start.lua puts the box group into the stage only while this
-- flag is off, so this box, once opened, does not stand there again at the next visit.
be:FLGset(131, 1)
