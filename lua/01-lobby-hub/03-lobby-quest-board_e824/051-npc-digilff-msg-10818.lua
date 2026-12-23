-- n_digilff_06.lua
-- Talk with copy 6 of the female Digi-Elves (n_digilff) in the lobby, who mostly gives hints about the game. Started
-- by hit_n_digilff.lua when a player hits her; her lines follow the story chapter (flags 1 to 6 and 86), and while
-- Death Valley is open also flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        -- Flag 1, the lessons at the beginning: she explains that BITS, the money, buy items and weapons.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10818 = "TALKFONT02/font00/I<246>"
        funcOneMessage(mswk10818)
        mswk10819 = "TALKFONT02/font00/I<247>"
        funcOneMessage(mswk10819)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        -- The developers' warning about a gap in the talk's conditions. It shows nothing and is never reached; the
        -- same in each chapter below.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    -- Flag 2, Death Valley is open. Leomon is not free yet: a hint that enemies with crowns are worth beating for
    -- items not on sale.
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10820 = "TALKFONT02/font00/I<248>"
        funcOneMessage(mswk10820)
        mswk10821 = "TALKFONT02/font00/I<249>"
        funcOneMessage(mswk10821)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        -- Several Digi-Elf talks set flag 0 at this point of the story. No script of this stage asks for it; what it
        -- is for is not known.
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        -- Leomon is free: a hint that captured Digi-Elves, once helped, may have work to offer.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10822 = "TALKFONT02/font00/I<250>"
        funcOneMessage(mswk10822)
        mswk10823 = "TALKFONT02/font00/I<251>"
        funcOneMessage(mswk10823)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        -- Flag 3, Death Valley's boss is beaten: a hint how the Emergency Console and a second console open the gate
        -- to a special booth.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10824 = "TALKFONT02/font00/I<252>"
        funcOneMessage(mswk10824)
        mswk10825 = "TALKFONT02/font00/I<253>"
        funcOneMessage(mswk10825)
        mswk10826 = "TALKFONT02/font00/I<254>"
        funcOneMessage(mswk10826)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        -- Flag 4, Dry Land is open: she reports four X Virus Generators there that must be destroyed.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10827 = "TALKFONT02/font00/I<255>"
        funcOneMessage(mswk10827)
        mswk10828 = "TALKFONT02/font00/I<256>"
        funcOneMessage(mswk10828)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        -- Flag 5, Venom Jungle is open: she worries that the Commanders are getting exhausted.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10829 = "TALKFONT02/font00/I<257>"
        funcOneMessage(mswk10829)
        mswk10830 = "TALKFONT02/font00/I<258>"
        funcOneMessage(mswk10830)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        -- Flag 6, Machine Pit is open: she promises support against the Mecha Rogue boss.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10831 = "TALKFONT02/font00/I<259>"
        funcOneMessage(mswk10831)
        mswk10832 = "TALKFONT02/font00/I<260>"
        funcOneMessage(mswk10832)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        -- Flag 86, the main story is cleared: she praises the party and asks it to go on protecting the Digital
        -- World.
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10833 = "TALKFONT02/font00/I<261>"
        funcOneMessage(mswk10833)
        mswk10834 = "TALKFONT02/font00/I<262>"
        funcOneMessage(mswk10834)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
