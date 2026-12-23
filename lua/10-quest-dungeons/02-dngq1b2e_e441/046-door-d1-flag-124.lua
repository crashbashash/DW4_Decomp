-- hit_g_dbutton1.lua
-- Runs when a g_dbutton1 button is hit. One button (0 on normal, 2 on hard, 3 on very hard) opens door 2 and uses up
-- all the others; pressing every other button without it opens door 5 instead. Flags 124 to 129 remember the buttons,
-- 133 and 135 the two doors. No other script opens door 5; what lies behind the two doors is not known.

-- Normal: two buttons. Button 0 opens door 2, button 1 alone opens door 5.
if be:SYSgetDifficulty() == 0 then
    if be:MDLgetRamNo() == 0 and be:FLGisOn(124) ~= 1 then
        be:FLGset(124, 1)
        -- Marks button 1 as used too: whoever presses button 0 first can no longer open door 5.
        be:FLGset(125, 1)
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON", 30)
        -- Flag 133: door 2 is open. The wall switch g_dwbutton1 may have opened it already.
        if be:FLGisOn(133) ~= 1 then
            be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
            be:FLGset(133, 1)
            -- Flag 134: door 3 is open too. The wall switch g_dwbutton1, which opens and shuts both doors, is then
            -- kept pressed (flag 130), so nobody can shut them.
            if be:FLGisOn(134) == 1 then
                be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON", 30)
                be:FLGset(130, 1)
            end
        end
    elseif be:MDLgetRamNo() == 1 and be:FLGisOn(125) ~= 1 then
        be:FLGset(125, 1)
        be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
        -- Flag 135: door 5 is open; start.lua shows it open on a later visit.
        be:FLGset(135, 1)
    end
-- Hard: four buttons. 0, 1 and 3 together open door 5, in any order.
elseif be:SYSgetDifficulty() == 1 then
    if be:MDLgetRamNo() == 0 and be:FLGisOn(124) ~= 1 then
        be:FLGset(124, 1)
        -- Are the other two pressed already? Then this was the last one.
        if be:FLGisOn(125) + be:FLGisOn(127) == 2 then
            be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
            be:FLGset(135, 1)
        end
    elseif be:MDLgetRamNo() == 1 and be:FLGisOn(125) ~= 1 then
        be:FLGset(125, 1)
        if be:FLGisOn(124) + be:FLGisOn(127) == 2 then
            be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
            be:FLGset(135, 1)
        end
    -- Button 2 opens door 2 and uses up the three others.
    elseif be:MDLgetRamNo() == 2 and be:FLGisOn(126) ~= 1 then
        be:FLGset(124, 1)
        be:FLGset(125, 1)
        be:FLGset(126, 1)
        be:FLGset(127, 1)
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON", 30)
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON", 30)
        be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON", 30)
        if be:FLGisOn(133) ~= 1 then
            be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
            be:FLGset(133, 1)
            if be:FLGisOn(134) == 1 then
                be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON", 30)
                be:FLGset(130, 1)
            end
        end
    elseif be:MDLgetRamNo() == 3 and be:FLGisOn(127) ~= 1 then
        be:FLGset(127, 1)
        if be:FLGisOn(124) + be:FLGisOn(125) == 2 then
            be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
            be:FLGset(135, 1)
        end
    end
-- Very hard: six buttons. 0, 1, 2, 4 and 5 together open door 5, in any order.
elseif be:SYSgetDifficulty() == 2 then
    if be:MDLgetRamNo() == 0 and be:FLGisOn(124) ~= 1 then
        be:FLGset(124, 1)
        -- Are the other four pressed already? Then this was the last one.
        if be:FLGisOn(125) + be:FLGisOn(126) + be:FLGisOn(128) + be:FLGisOn(129) == 4 then
            be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
            be:FLGset(135, 1)
        end
    elseif be:MDLgetRamNo() == 1 and be:FLGisOn(125) ~= 1 then
        be:FLGset(125, 1)
        if be:FLGisOn(124) + be:FLGisOn(126) + be:FLGisOn(128) + be:FLGisOn(129) == 4 then
            be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
            be:FLGset(135, 1)
        end
    elseif be:MDLgetRamNo() == 2 and be:FLGisOn(126) ~= 1 then
        be:FLGset(126, 1)
        if be:FLGisOn(124) + be:FLGisOn(125) + be:FLGisOn(128) + be:FLGisOn(129) == 4 then
            be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
            be:FLGset(135, 1)
        end
    -- Button 3 opens door 2 and uses up the five others.
    elseif be:MDLgetRamNo() == 3 and be:FLGisOn(127) ~= 1 then
        be:FLGset(124, 1)
        be:FLGset(125, 1)
        be:FLGset(126, 1)
        be:FLGset(127, 1)
        be:FLGset(128, 1)
        be:FLGset(129, 1)
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON", 30)
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON", 30)
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON", 30)
        be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_SILENTON", 30)
        be:sd("MODELCTRL", "g_dbutton1", 5, "SQ_SILENTON", 30)
        if be:FLGisOn(133) ~= 1 then
            be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
            be:FLGset(133, 1)
            if be:FLGisOn(134) == 1 then
                be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON", 30)
                be:FLGset(130, 1)
            end
        end
    elseif be:MDLgetRamNo() == 4 and be:FLGisOn(128) ~= 1 then
        be:FLGset(128, 1)
        if be:FLGisOn(124) + be:FLGisOn(125) + be:FLGisOn(126) + be:FLGisOn(129) == 4 then
            be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
            be:FLGset(135, 1)
        end
    elseif be:MDLgetRamNo() == 5 and be:FLGisOn(129) ~= 1 then
        be:FLGset(129, 1)
        if be:FLGisOn(124) + be:FLGisOn(125) + be:FLGisOn(126) + be:FLGisOn(128) == 4 then
            be:sd("MODELCTRL", "g_d1door", 5, "SQ_SWON", 30)
            be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
            be:FLGset(135, 1)
        end
    end
else
    -- Developers' warning about an unexpected difficulty; it is never shown.
    be:MsgBox("エラー：難易度が想定外です。")
end
