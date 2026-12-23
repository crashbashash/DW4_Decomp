-- n_digilfm_03.lua
-- Talk with copy 3 of the Digi-Elves n_digilfm, a resident of the lobby without a shop or quest. Started by
-- hit_n_digilfm.lua when a player hits him; his lines follow the story chapter (flags 1 to 6 and 86), and while Death
-- Valley is open also flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        -- Flag 1, the lessons at the beginning: he explains why so few are in the Main Lobby.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10460 = "TALKFONT02/font00/I<279>"
        funcOneMessage(mswk10460)
        mswk10461 = "TALKFONT02/font00/I<280>"
        funcOneMessage(mswk10461)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        -- The developers' warning about a gap in the talk's conditions. It shows nothing and is never reached; the
        -- same in each chapter below.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    -- Flag 2, Death Valley is open. Leomon is not free yet: some D.S.G. members are stuck outside because the gates
    -- were closed.
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10462 = "TALKFONT02/font00/I<281>"
        funcOneMessage(mswk10462)
        mswk10463 = "TALKFONT02/font00/I<282>"
        funcOneMessage(mswk10463)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        -- Several Digi-Elf talks set flag 0 at this point of the story. No script of this stage asks for it; what it
        -- is for is not known.
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        -- Leomon is free: he finds that something is strange about him.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10464 = "TALKFONT02/font00/I<283>"
        funcOneMessage(mswk10464)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        -- Flag 3, Death Valley's boss is beaten: he fears that the X Virus will take over the Digital World.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10465 = "TALKFONT02/font00/I<284>"
        funcOneMessage(mswk10465)
        mswk10466 = "TALKFONT02/font00/I<285>"
        funcOneMessage(mswk10466)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        -- Flag 4, Dry Land is open: relieved for now, he warns of another attack.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10467 = "TALKFONT02/font00/I<286>"
        funcOneMessage(mswk10467)
        mswk10468 = "TALKFONT02/font00/I<287>"
        funcOneMessage(mswk10468)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        -- Flag 5, Venom Jungle is open: he wonders what the Commanders plan, as little is known of the enemy.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10469 = "TALKFONT02/font00/I<288>"
        funcOneMessage(mswk10469)
        mswk10470 = "TALKFONT02/font00/I<289>"
        funcOneMessage(mswk10470)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        -- Flag 6, Machine Pit is open: he warns of the traps of Mecha Rogue X.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10471 = "TALKFONT02/font00/I<290>"
        funcOneMessage(mswk10471)
        mswk10472 = "TALKFONT02/font00/I<291>"
        funcOneMessage(mswk10472)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        -- Flag 86, the main story is cleared: he is glad that peace has returned.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10473 = "TALKFONT02/font00/I<292>"
        funcOneMessage(mswk10473)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
