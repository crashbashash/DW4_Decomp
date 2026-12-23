-- n_digilff_02.lua
-- Talk with the status staff member, copy 2 of the lobby's Digi-Elves (n_digilff), started when a player talks to
-- her. She asks whether the player wants to learn about the Status Screen; bML02092 then offers the choice between
-- hearing the explanation and ending the talk.
if 1 == 1 then
    if 1 == 1 then
        -- The third value is the speaker's name, 'Status Staff'.
        funcOpenMessage("talk", "n_digilff", "ステータス・スタッフ")
        mswk10050 = "TALKFONT02/font00/I<402>"
        funcOneMessage(mswk10050)
        be:DMsetLua("bML02092.lua")
        be:DMrun()
    else
        -- Never reached, both conditions are always true. The developers' warning says that the control of the talk
        -- has a gap.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
