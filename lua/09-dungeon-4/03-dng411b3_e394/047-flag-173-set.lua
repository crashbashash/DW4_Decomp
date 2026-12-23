-- gbox17.lua
-- Runs when box group 17 of this stage, a single box, is finished and sets flag 173. start.lua starts the group only
-- while that flag is off, so this box does not stand there again when the stage is next loaded. No door depends on
-- it.
be:FLGset(173, 1)
