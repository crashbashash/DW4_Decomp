-- hit_g_d3pedstal.lua
-- When a player hits the pedestal and the right offering has not been made yet (flag 121 off), picks the next item on
-- the offering list that is owned and asks whether to offer it. The first answer runs the offering script
-- (putitemyes.lua); the second lets players and enemies move again.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
-- Flag 121: the right offering has been made; the pedestal then no longer reacts. Nor does it while a scene is
-- playing.
if be:FLGisOn(121) ~= 1 and be:DMgetCount() == 0 then
    local local_2 = 0
    local local_3
    g_npcRamNo = be:MDLgetRamNo()
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    -- The scene waits until the player who hit the pedestal stands still.
    be:DMchkSD("PLAYER", playerName, shootRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    -- Goes on from the item asked about last, so that each hit offers the next one. After the end of the list it
    -- begins again.
    while local_2 == 0 do
        g_putItemSelection = g_putItemSelection + 1
        -- start.lua makes the list, five items for each difficulty. The first is always the Strange Figurine.
        if not g_putItemList[g_putItemSelection] then
            g_putItemSelection = 1
        end
        local_3 = g_putItemList[g_putItemSelection]
        if local_3.category == "flag" then
            -- Key item 11, the Strange Figurine.
            if be:SYSctlFlagFolder("IS", local_3.number) == 1 then
                local_2 = 1
                break
            else
                -- Developers' warning, not shown: the party should at least have the key item. The loop ends all the
                -- same, and the question about the figurine is asked although it is missing.
                be:MsgBox("少なくともフラグアイテムを持っている必要があります。")
                break
            end
        elseif local_3.category == "weapon" then
            -- Asks only player 1 (number 0) for the item, as do the checks below. An item he does not have is passed
            -- over.
            if be:SYSctlDeviceFolder("IS", 0, "weapon", local_3.number, 0, 0) == 1 then
                local_2 = 1
                break
            end
        elseif local_3.category == "armor1" then
            if be:SYSctlDeviceFolder("IS", 0, "armor1", local_3.number, 0, 0) == 1 then
                local_2 = 1
                break
            end
        elseif local_3.category == "armor2" then
            if be:SYSctlDeviceFolder("IS", 0, "armor2", local_3.number, 0, 0) == 1 then
                local_2 = 1
                break
            end
        elseif local_3.category == "abChip" then
            if be:SYSctlDeviceFolder("IS", 0, "abChip", local_3.number, 0, 0) == 1 then
                local_2 = 1
                break
            end
        elseif local_3.category == "disk" then
            if be:SYSctlDiskFolder("IS", 0, local_3.number, 0) == 1 then
                local_2 = 1
                break
            end
        else
            -- Developers' warning, not shown: wrong category in the offering list.
            be:MsgBox("Lua内でのお供えのカテゴリ指定にミスがあります。")
            break
        end
    end
    -- Three waits: until the window is there, until it begins to open, until it has opened.
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    -- msgNo of the list entry chooses the question and its two answers, one set for each item. start.lua names the
    -- texts.
    if local_3.msgNo == 1 then
        funcOneMessage(mswk61021)
        funcChoiceMessage(mswk61022, mswk61023)
    elseif local_3.msgNo == 2 then
        funcOneMessage(mswk61024)
        funcChoiceMessage(mswk61025, mswk61026)
    elseif local_3.msgNo == 3 then
        funcOneMessage(mswk61027)
        funcChoiceMessage(mswk61028, mswk61029)
    elseif local_3.msgNo == 4 then
        funcOneMessage(mswk61030)
        funcChoiceMessage(mswk61031, mswk61032)
    elseif local_3.msgNo == 5 then
        funcOneMessage(mswk61033)
        funcChoiceMessage(mswk61034, mswk61035)
    elseif local_3.msgNo == 6 then
        funcOneMessage(mswk61036)
        funcChoiceMessage(mswk61037, mswk61038)
    elseif local_3.msgNo == 7 then
        funcOneMessage(mswk61039)
        funcChoiceMessage(mswk61040, mswk61041)
    elseif local_3.msgNo == 8 then
        funcOneMessage(mswk61042)
        funcChoiceMessage(mswk61043, mswk61044)
    elseif local_3.msgNo == 9 then
        funcOneMessage(mswk61045)
        funcChoiceMessage(mswk61046, mswk61047)
    elseif local_3.msgNo == 10 then
        funcOneMessage(mswk61048)
        funcChoiceMessage(mswk61049, mswk61050)
    elseif local_3.msgNo == 11 then
        funcOneMessage(mswk61051)
        funcChoiceMessage(mswk61052, mswk61053)
    elseif local_3.msgNo == 12 then
        funcOneMessage(mswk61054)
        funcChoiceMessage(mswk61055, mswk61056)
    elseif local_3.msgNo == 13 then
        funcOneMessage(mswk61057)
        funcChoiceMessage(mswk61058, mswk61059)
    else
        -- Developers' warning, not shown: wrong text number in the offering list.
        be:MsgBox("Lua内でのお供えのメッセージ番号にミスがあります。")
    end
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    -- The line chosen: 0 offers the item, 1 does not.
    be:DMswtSD("SELECTCTRL", "i_messcr", 0, "GETSELECT")
    be:DMcase(0)
    -- Takes the item and puts it on the pedestal: a wrong one brings a quake and, above the lowest difficulty, a
    -- trap; the right one sets flag 121.
    be:DMsetLua("putitemyes.lua")
    be:DMcase(1)
    be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
    be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
    be:DMswtEnd()
    be:DMrun()
end
