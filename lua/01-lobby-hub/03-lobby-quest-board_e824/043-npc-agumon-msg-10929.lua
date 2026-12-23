-- n_agumon_00.lua
-- Talk with Agumon in the lobby (copy 0), started by hit_n_agumon.lua when a player hits him. His lines change with
-- the story chapter (flags 1 to 6 and 86), and while Death Valley is open also with flag 20 (Leomon is free, Goblin
-- Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        -- Flag 1, the lessons at the beginning: he sends the player off to Commander Ophanimon in the Command Room.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10929 = "TALKFONT02/font00/I<145>"
        funcOneMessage(mswk10929)
        mswk10930 = "TALKFONT02/font00/I<146>"
        funcOneMessage(mswk10930)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        -- The developers' warning about a gap in the talk's conditions. It shows nothing and is never reached; the
        -- same in each chapter below.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    -- Flag 2, Death Valley is open. Leomon is not free yet: Agumon admires the mission the Commander gave and wishes
    -- luck.
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10931 = "TALKFONT02/font00/I<147>"
        funcOneMessage(mswk10931)
        mswk10932 = "TALKFONT02/font00/I<148>"
        funcOneMessage(mswk10932)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        -- Leomon is free: he praises the player for helping him.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10933 = "TALKFONT02/font00/I<149>"
        funcOneMessage(mswk10933)
        mswk10934 = "TALKFONT02/font00/I<150>"
        funcOneMessage(mswk10934)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        -- Flag 3, Death Valley's boss is beaten: he knows nothing of the Protection System and asks where the enemy
        -- is.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10935 = "TALKFONT02/font00/I<151>"
        funcOneMessage(mswk10935)
        mswk10936 = "TALKFONT02/font00/I<152>"
        funcOneMessage(mswk10936)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        -- Flag 4, Dry Land is open: he is puzzled by the X Virus and the Mecha Rogues.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10937 = "TALKFONT02/font00/I<153>"
        funcOneMessage(mswk10937)
        mswk10938 = "TALKFONT02/font00/I<154>"
        funcOneMessage(mswk10938)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        -- Flag 5, Venom Jungle is open: he is impressed that MaloMyotismon was defeated.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10939 = "TALKFONT02/font00/I<155>"
        funcOneMessage(mswk10939)
        mswk10940 = "TALKFONT02/font00/I<156>"
        funcOneMessage(mswk10940)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        -- Flag 6, Machine Pit is open: he advises against going to the enemy's headquarters.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10941 = "TALKFONT02/font00/I<157>"
        funcOneMessage(mswk10941)
        mswk10942 = "TALKFONT02/font00/I<158>"
        funcOneMessage(mswk10942)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        -- Flag 86, the main story is cleared: he admires the player for beating the Mecha Rogue boss.
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10943 = "TALKFONT02/font00/I<159>"
        funcOneMessage(mswk10943)
        mswk10944 = "TALKFONT02/font00/I<160>"
        funcOneMessage(mswk10944)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
