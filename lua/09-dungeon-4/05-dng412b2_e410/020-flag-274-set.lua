-- gbox04.lua
-- When box group 4 is finished, sets flag 274. The stage's start brings this box only while the flag is off, so it
-- does not stand there again on later visits.
be:FLGset(274, 1)
