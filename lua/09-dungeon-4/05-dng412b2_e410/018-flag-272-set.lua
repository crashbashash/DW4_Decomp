-- gbox02.lua
-- When box group 2 is finished, sets flag 272. The stage's start brings this box only while the flag is off, so it
-- does not stand there again on later visits.
be:FLGset(272, 1)
