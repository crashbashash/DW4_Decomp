-- gbox06.lua
-- When box group 6 is finished, sets flag 276. The stage's start brings this box only while the flag is off, so it
-- does not stand there again on later visits.
be:FLGset(276, 1)
