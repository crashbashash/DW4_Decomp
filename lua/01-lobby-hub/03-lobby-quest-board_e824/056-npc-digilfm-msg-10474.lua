-- n_digilfm_04.lua
-- Talk with copy 4 of the Digi-Elves n_digilfm, a lobby resident who saves up for a present for a girl he likes.
-- Started by hit_n_digilfm.lua when a player hits him; his lines follow the story chapter (flags 1 to 6 and 86), and
-- while Death Valley is open also flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        -- Flag 1, the lessons at the beginning: he lacks the BITS, the money, for the present.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10474 = "TALKFONT02/font00/I<293>"
        funcOneMessage(mswk10474)
        mswk10475 = "TALKFONT02/font00/I<294>"
        funcOneMessage(mswk10475)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        -- The developers' warning about a gap in the talk's conditions. It shows nothing and is never reached; the
        -- same in each chapter below.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    -- Flag 2, Death Valley is open. Leomon is not free yet: he is glad not to be in the Exploration Force.
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10476 = "TALKFONT02/font00/I<295>"
        funcOneMessage(mswk10476)
        mswk10477 = "TALKFONT02/font00/I<296>"
        funcOneMessage(mswk10477)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        -- Several Digi-Elf talks set flag 0 at this point of the story. No script of this stage asks for it; what it
        -- is for is not known.
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        -- Leomon is free: he has heard about Leomon's Exploration Force and is proud of the player.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10478 = "TALKFONT02/font00/I<297>"
        funcOneMessage(mswk10478)
        mswk10479 = "TALKFONT02/font00/I<298>"
        funcOneMessage(mswk10479)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        -- Flag 3, Death Valley's boss is beaten: the lobby is under attack. He points out the Emergency Console,
        -- which needs the Ophanimon ID.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10480 = "TALKFONT02/font00/I<299>"
        funcOneMessage(mswk10480)
        mswk10481 = "TALKFONT02/font00/I<300>"
        funcOneMessage(mswk10481)
        mswk10482 = "TALKFONT02/font00/I<301>"
        funcOneMessage(mswk10482)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        -- Flag 4, Dry Land is open: the two Commanders have stopped the X Virus, but it still spreads outside the
        -- server.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10483 = "TALKFONT02/font00/I<302>"
        funcOneMessage(mswk10483)
        mswk10484 = "TALKFONT02/font00/I<303>"
        funcOneMessage(mswk10484)
        mswk10485 = "TALKFONT02/font00/I<304>"
        funcOneMessage(mswk10485)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        -- Flag 5, Venom Jungle is open: the Commanders cannot move, so he puts his hope in the party.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10486 = "TALKFONT02/font00/I<305>"
        funcOneMessage(mswk10486)
        mswk10487 = "TALKFONT02/font00/I<306>"
        funcOneMessage(mswk10487)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        -- Flag 6, Machine Pit is open: he wonders what the Mecha Rogues' boss is like.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10488 = "TALKFONT02/font00/I<307>"
        funcOneMessage(mswk10488)
        mswk10489 = "TALKFONT02/font00/I<308>"
        funcOneMessage(mswk10489)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        -- Flag 86, the main story is cleared: he wants to collect items to pay for the present.
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10490 = "TALKFONT02/font00/I<309>"
        funcOneMessage(mswk10490)
        mswk10491 = "TALKFONT02/font00/I<310>"
        funcOneMessage(mswk10491)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
