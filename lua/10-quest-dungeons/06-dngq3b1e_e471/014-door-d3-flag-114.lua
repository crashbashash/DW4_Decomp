-- hit_g_dbutton1.lua
-- Runs when a g_dbutton1 switch is hit; each works once and sets its own flag (114 to 118). Switches 0, 1 and 2 open
-- doors 2, 3 and 6. Only on very hard, switch 3 opens doors 8 and 9 while flag 121 is on, and switch 4 shuts door 10;
-- why it shuts a door is not known.

-- Flags 114 to 116 also tell start.lua to have the switch pressed and its door open when the party comes back.
if be:MDLgetRamNo() == 0 and be:FLGisOn(114) ~= 1 then
    be:FLGset(114, 1)
    -- The door starts to open after half a second; its invisible wall goes a little later.
    be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(115) ~= 1 then
    be:FLGset(115, 1)
    be:sd("MODELCTRL", "g_d3door", 3, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
elseif be:MDLgetRamNo() == 2 and be:FLGisOn(116) ~= 1 then
    -- Flag 116 also lets matt02.lua shut door 6 again, once, when a player enters its area.
    be:FLGset(116, 1)
    be:sd("MODELCTRL", "g_d3door", 6, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
end
-- Difficulty 2 is very hard.
if be:SYSgetDifficulty() == 2 then
    -- Flag 121 is on when the exit area can end the quest; no script of this stage sets it. Flag 117 keeps this
    -- switch from working twice.
    if be:MDLgetRamNo() == 3 and be:FLGisOn(117) ~= 1 and be:FLGisOn(121) == 1 then
        be:FLGset(117, 1)
        be:sd("MODELCTRL", "g_d3door", 8, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
        be:sd("MODELCTRL", "g_d3door", 9, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
    -- Flag 118 keeps this switch from working twice.
    elseif be:MDLgetRamNo() == 4 and be:FLGisOn(118) ~= 1 then
        be:FLGset(118, 1)
        -- Here the door is shut and its invisible wall becomes solid.
        be:sd("MODELCTRL", "g_d3door", 10, "SQ_SWOF", 30)
        be:sd("HITLANDMODEL", "doorwall11", 0, "ONHIT", 45)
    end
end
