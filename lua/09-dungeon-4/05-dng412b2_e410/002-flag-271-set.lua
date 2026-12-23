-- gbox01.lua
-- When box group 1 is finished, sets flag 271. The stage's start brings this box only while the flag is off, so it
-- does not stand there again on later visits.
be:FLGset(271, 1)
