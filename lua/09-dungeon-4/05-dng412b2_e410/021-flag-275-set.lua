-- gbox05.lua
-- When box group 5 is finished, sets flag 275. The stage's start brings this box only while the flag is off, so it
-- does not stand there again on later visits.
be:FLGset(275, 1)
