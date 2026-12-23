-- gbox20.lua
-- Runs when box group 20 of this stage is finished and sets flag 179. The stage's setup (start.lua) brings this box
-- only while that flag is off, so it does not stand there again on a later visit. Nothing else follows from it.
be:FLGset(179, 1)
