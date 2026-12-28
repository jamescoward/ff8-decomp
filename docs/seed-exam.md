# How the SeeD exam is marked

Read on 27 December 2026 from the rooms' scripts on disc 1 (`port/tools/field_script.py`), and compared with what the running game
gives. Numbers like 724 are the field scripts' variables: bytes, or halfwords where it says so, counted from offset 0xD60 of
`g_gameState`. What a variable holds is described, not named.

The game shows its own result in room 223, on the evening after Dollet: five marks out of 100 and the rank. The points on that page are
only for show. Each mark also adds something to the rank or takes something from it, which the page doesn't say. The port's report shows both
(`port/runtime/exam.c`).

## The rank

Variable 16 (halfword, `seedExp`) is the rank times 100. A new game starts it at 500, rank 5, and nothing changes it before room 223,
since the salary is off until then. That room's script adds, in this order: Conduct, Attack, Spirit, Attitude and Judgment, then the
bonus, then the penalty. `ADDSEEDLEVEL` keeps the sum at 100 or more after every step. In the end anything over 1000 becomes 1000, so the best rank
is 10. The rank is the sum divided by 100, without the rest: 799 is rank 7.

## The marks

**Conduct** is the time left on the countdown of 30 minutes at the shore, in seconds, in variable 724 (halfword). Room 340 takes it from the timer
when the party runs for the landing craft with the robot behind it, and room 339 when they come up to Quistis there after the robot is gone.

| Seconds left | Points | Rank |
|---|---|---|
| 1500 and more | 100 | +80 |
| 1440 to 1499 | 90 | +70 |
| 1380 to 1439 | 80 | +60 |
| 1200 to 1379 | 70 | +50 |
| 1140 to 1199 | 60 | +30 |
| 1020 to 1139 | 50 | +20 |
| 900 to 1019 | 40 | +10 |
| 600 to 899 | 30 | 0 |
| 360 to 599 | 20 | -30 |
| 180 to 359 | 10 | -50 |
| under 180 | 0 | -100 |

**Judgment** has nothing to do with Dollet. It is the time left in the Fire Cavern when Ifrit is beaten, in variable 732 (halfword), which room 130
takes from the timer and stops it. The player chose the limit: 10, 20, 30 or 40 minutes. Time to spare counts against them, so a
long limit costs points however fast they are.

| Seconds to spare | Points | Rank |
|---|---|---|
| under 8 | 100 | +100 |
| 8 to 29 | 90 | +80 |
| 30 to 59 | 80 | +70 |
| 60 to 119 | 70 | +50 |
| 120 to 179 | 60 | +30 |
| 180 to 599 | 50 | 0 |
| 600 to 659 | 40 | -50 |
| 660 to 719 | 30 | -60 |
| 720 to 779 | 20 | -70 |
| 780 to 839 | 10 | -80 |
| 840 to 899 | 5 | -90 |
| 900 and more | 0 | -100 |

**Attack** is the number of enemies beaten in Dollet, in variable 726 (halfword). Room 339 keeps the sum of all characters' kills (variable 68, a
word) at the landing, and takes that from the sum at the end. What a Guardian Force kills goes on its own count (`gfs[].kills`,
in `src/battle/bc_object7.c`), so it doesn't count here: whoever wins every battle with summons can end with 0.

| Enemies | Points | Rank |
|---|---|---|
| 75 and more | 100 | +100 |
| 25 to 74 | 80 | +25, and one more for each enemy |
| 20 to 24 | 50 | +50 |
| 15 to 19 | 30 | 0 |
| 10 to 14 | 20 | -50 |
| under 10 | 0 | -100 |
| exactly 7 | 50 | +50 |

The last line is really there. The script asks for it first, and I don't know why.

**Spirit** is the number of battles fled from in Dollet, in variable 729 (byte), counted like the enemies, from variable 26 (halfword,
`battlesEscaped`).

| Battles | Points | Rank |
|---|---|---|
| 0 or 1 | 100 | +100 |
| 2 | 70 | +50 |
| 3 or 4 | 50 | 0 |
| 5 to 9 | 30 | -10 for each battle |
| 10 and more | 0 | -100 |

**Attitude** is a sum of deductions, in variable 728 (byte). It is 0 at the landing.

| What | Room | Adds |
|---|---|---|
| Hiding from the robot in the pub, which it breaks into. It is then gone for good | 342 | 20 |
| The robot crosses the square while the dog is still there: nobody has talked to it since the way back began | 332, 333 | 10 |
| Jumping down the cliff after Seifer, and not taking the path | 323 | 5 |
| Talking to Biggs, who lies on the roof | 312 | 2 each time |
| Talking to a candidate of another squad | 315, 342 | 1 each time |
| Talking to a wounded soldier on the way up the hill | 322 | 1 each time |
| Talking to Seifer, or walking out of the square, while the squad has to wait there | 330 | 1 each time |
| Talking to Seifer in front of the pub | 342 | 1 each time |
| Talking to Zell in the square | 332, 333 | 1 each time |
| Going back to Quistis at the landing craft before the retreat | 339 | 1 each time |

| Sum | Points | Rank |
|---|---|---|
| 0 | 100 | +100 |
| 1 to 8 | 80 | +70 |
| 9 to 13 | 70 | +50 |
| 14 to 17 | 50 | +30 |
| 18 to 24 | 30 | 0 |
| 25 and more | 10 | -2 for each point |

**The bonus**: +150 when the robot was beaten for good in a battle. That is bit 64 of variable 530, without bit 128, which hiding in the pub
sets too. The game's page then has a line more, which says 100. It also calls the fifth mark something else on that page, but it is the same number.

**The penalty**: -100, a whole rank, for something before the exam. In the hallway on the second floor (room 139) a student asks to
see the gunblade. Whoever shows it is caught by a teacher (bit 64 of variable 460). The game's page says nothing of it.

## What can't happen

The mission can't be left early. Until the order to retreat, Quistis sends the squad back, for one point of Attitude. Not to follow orders only
costs those points.

## What stays

| Variable | Until |
|---|---|
| 732, and the bits of 530 and 460 | the end of the game, on disc 1 as far as its rooms go |
| 724 | Timber, where room 893 uses it for the plan with the train (variable 256 is over 245 by then) |
| 726, 728, 729 | the same, some rooms later |

Bit 32 of variable 530 is the jump down the cliff. What the other deductions were made of is kept nowhere, only their sum.
