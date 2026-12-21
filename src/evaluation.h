/*******************************************************************************
Firenzina is a UCI chess playing engine by
Kranium (Norman Schmidt), Yuri Censor (Dmitri Gusev) and ZirconiumX (Matthew Brades).
Rededication: To the memories of Giovanna Tornabuoni and Domenico Ghirlandaio.
Special thanks to: Norman Schmidt, Jose Maria Velasco, Jim Ablett, Jon Dart, Andrey Chilantiev, Quoc Vuong.
Firenzina is a clone of Fire 2.2 xTreme by Kranium (Norman Schmidt). 
Firenzina is a derivative (via Fire) of FireBird by Kranium (Norman Schmidt) 
and Sentinel (Milos Stanisavljevic). Firenzina is based (via Fire and FireBird)
on Ippolit source code: http://ippolit.wikispaces.com/
Ippolit authors: Yakov Petrovich Golyadkin, Igor Igorovich Igoronov,
and Roberto Pescatore 
Ippolit copyright: (C) 2009 Yakov Petrovich Golyadkin
Ippolit date: 92th and 93rd year from Revolution
Ippolit owners: PUBLICDOMAIN (workers)
Ippolit dedication: To Vladimir Ilyich
"This Russian chess ship is a truly glorious achievement of the
 October Revolution and Decembrists movement!"

Firenzina is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

Firenzina is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program. If not, see http://www.gnu.org/licenses/.
*******************************************************************************/

typedef struct
	{
	uint64 RandKey;
	uint8 pad[56];
	} RAND;
static RAND Rand[MaxCPUs];

#define Ranks78 0xffff000000000000
#define Ranks678 0xffffff0000000000
#define Ranks12 0x000000000000ffff
#define Ranks123 0x00000000000ffffff

#define EvalTweak 0x12345678
#define GetEvalHash(Z) EvalHash[(Z ^ EvalTweak) & EvalHashMask]

#define QueenEnd ((Position->Dyn->flags & 28) == 4)
#define RookEnd ((Position->Dyn->flags & 28) == 8)

#define WhiteMinorOnly (Position->Dyn->flags & 32)
#define BlackMinorOnly (Position->Dyn->flags & 64)

#define EvalTweak 0x12345678
#define GetEvalHash(Z) EvalHash[(Z ^ EvalTweak) & EvalHashMask]

#define QueenEnd ((Position->Dyn->flags & 28) == 4)
#define RookEnd ((Position->Dyn->flags & 28) == 8)
#define BishopKnightMate (Position->Dyn->flags & 128)
#define MaxDist(i,j) (MAX (FileDistance (i, j), RankDistance (i, j)))
#define MinDist(i,j) (MIN (FileDistance (i, j), RankDistance (i, j)))
#define WhiteMinorOnly (Position->Dyn->flags & 32)
#define BlackMinorOnly (Position->Dyn->flags & 64)
#define WhiteHasPiece (wBitboardOcc ^ (wBitboardK | wBitboardP))
#define BlackHasPiece (bBitboardOcc ^ (bBitboardK | bBitboardP))
#define wOutpost 0x00007e7e7e000000
#define bOutpost 0x0000007e7e7e0000
#define KingSafetyDivider 8
#define Bitboard2(x, y) (1ULL << (x))|(1ULL << (y))

#define PawnAntiMobility Score(3, 10)
#define MobQ(Y) Score (2, 2) * POPCNT (Y)
#define MobB(Y, Z) Score (5, 5) * POPCNT (Y & Z)
#define MobR(Y) Score (2, 3) * POPCNT (Y)
#define MobN(Y, Z) Score (6, 8) * POPCNT (Y & Z)

#define xrayB0 Score(0, 0)
#define xrayBmP Score(3, 5)
#define xrayBmN Score(3, 5)
#define xrayBmK Score(3, 5)
#define xrayBmB Score(0, 0)
#define xrayBmR Score(3, 5)
#define xrayBmQ Score(0, 0)
#define xrayBoP Score(2, 5)
#define xrayBoN Score(2, 5)
#define xrayBoK Score(0, 0)
#define xrayBoB Score(0, 0)
#define xrayBoR Score(15, 25)
#define xrayBoQ Score(10, 20)
#define xrayR0 Score(0, 0)
#define xrayRmP Score(0, 0)
#define xrayRmN Score(3, 5)
#define xrayRmK Score(3, 5)
#define xrayRmB Score(3, 5)
#define xrayRmR Score(0, 0)
#define xrayRmQ Score(0, 0)
#define xrayRoP Score(2, 5)
#define xrayRoN Score(2, 5)
#define xrayRoK Score(0, 0)
#define xrayRoB Score(2, 5)
#define xrayRoR Score(0, 0)
#define xrayRoQ Score(10, 20)

#define xQ0d Score(0, 0)
#define xQmPd Score(1, 2)
#define xQmNd Score(2, 4)
#define xQmKd Score(2, 4)
#define xQmBd Score(0, 0)
#define xQmRd Score(2, 4)
#define xQmQd Score(0, 0)
#define xQoPd Score(0, 0)
#define xQoNd Score(2, 5)
#define xQoKd Score(0, 0)
#define xQoBd Score(0, 0)
#define xQoRd Score(2, 5)
#define xQoQd Score(0, 0)
#define xQ0hv Score(0, 0)
#define xQmPhv Score(0, 0)
#define xQmNhv Score(2, 4)
#define xQmKhv Score(2, 4)
#define xQmBhv Score(2, 4)
#define xQmRhv Score(0, 0)
#define xQmQhv Score(0, 0)
#define xQoPhv Score(0, 0)
#define xQoNhv Score(2, 5)
#define xQoKhv Score(0, 0)
#define xQoBhv Score(2, 5)
#define xQoRhv Score(0, 0)
#define xQoQhv Score(0, 0)

/* ---- firenzina-jc fork: added positional knowledge -------------------------------
   Four terms the original eval has no knowledge of. Each is a UCI option so it can be
   turned off (weight 0) or tuned without a rebuild.

   1. rook behind a passed pawn  — Tarrasch's rule. A rook is worth more standing on the
      file of a passed pawn, behind it: it pushes the pawn and defends it. The same
      geometry works against an enemy passer (blockade from behind).
   2. space                      — safe squares on the 4 central files in the opponents'
      half that are not controlled by an enemy pawn. More room = better pieces.
   3. king tropism               — attacking pieces that stand close to the enemy king
      take part in the attack; distant ones do not. Weighted by Chebyshev distance.
   4. tempo                      — the side to move has the initiative (small midgame bonus).
   -------------------------------------------------------------------------------- */
#define ScaleQueenSide 0x0F0F0F0F0F0F0F0FULL   /* files a-d, for the Weiss wing scaling */
#define ScaleKingSide  0xF0F0F0F0F0F0F0F0ULL   /* files e-h */
#define SpaceMaskWhite 0x0000003C3C3C3C00ULL   /* files c-f, ranks 2-4 */
#define SpaceMaskBlack 0x003C3C3C3C000000ULL   /* files c-f, ranks 5-7 */
#define RookBehindOwnPassed Score(RookBehindPasser, RookBehindPasser + (RookBehindPasser >> 1))
#define RookBehindEnemyPassed Score(RookBehindPasser >> 1, RookBehindPasser)
#define SpaceSquare Score(SpaceWeight, SpaceWeight >> 1)
/* NB: the tempo term is added after the mg/eg blend, when Value is a plain centipawn
   int (not a packed Score) — scale it by the game phase instead. */

/* firenzina-jc, round 2 — more positional knowledge */
#define RimKnightPenalty Score(RimKnightWeight, RimKnightWeight >> 1)
#define KnightBlockadeScore Score(KnightBlockadeWeight, KnightBlockadeWeight + (KnightBlockadeWeight >> 1))
#define RookLiftScore Score(RookLiftWeight, RookLiftWeight >> 1)
#define RookQueenBatteryScore Score(BatteryWeight, BatteryWeight >> 1)
#define BishopVsKnightScore Score(BishopVsKnightWeight, BishopVsKnightWeight >> 1)
/* firenzina-jc: exchange sacrifice bundle (Petrosian bundle, from Maestro) */
#define ExchangeImbalanceScore Score(ExchangeImbalance, ExchangeImbalance)
#define RooklessEndingScore Score(0, RooklessEnding)

#define BishopTrapValue Score(40, 40)
#define BishopTrapGuardValue Score(40, 40)

#define QguardK Score(5, 2)
#define RguardK Score(3, 1)
#define BguardK Score(2, 1)
#define NguardK Score(4, 2)

#define DoubQueen7th Score(10, 15)
#define DoubRook7thKingPawn Score(10, 20)
#define MultipleAtt Score(15, 25)
#define Queen7th Score(5, 25)
#define KingAttUnguardedPawn Score(0, 5)

#define PattQ Score(8, 12)
#define RattQ Score(5, 5)
#define NattRQ Score(7, 10)
#define bAttRQ Score(7, 10)
#define PattR Score(7, 10)
#define PattN Score(5, 7)
#define PattB Score(5, 7)
#define bAttN Score(5, 5)
#define NattB Score(5, 5)
#define Qatt Score(4, 4)
#define RattBN Score(4, 5)
#define RattP Score(2, 3)
#define NattP Score(3, 4)
#define bAttP Score(3, 4)

#define RookHalfOpen Score(3, 6)
#define RookOpenFile Score(20, 10)
#define RookOpenDoubled Score(7, 3)
#define RookConnected Score(2, 2)
#define RookOpenFixedMinor Score(10, 0)
#define RookOpenMinor Score(15, 5)
#define RookHalfOpenPawn Score(5, 5)
#define RookHalfOpenKing Score(15, 0)
#define RookKing8th Score(5, 10)
#define Rook7thKingPawn Score(10, 30)
#define Rook6thKingPawn Score(5, 15)
#define OutpostBishop Score(1, 2)
#define OutpostBishopGuarded Score(3, 4)
#define OutpostRook Score(1, 2)
#define OutpostRookGuarded Score(3, 4)
#define OutpostKnight Score(2, 3)
#define OutpostKnightPawn Score(2, 3)
#define OutpostKnightAttacks Score(5, 5)
#define OutpostKnight5th Score(2, 2)
#define OutpostKnightONde Score(3, 3)

#define HitP Score(1, 0)
#define HitQ Score(1, 40)
#define HitR Score(1, 25)
#define HitN Score(1, 15)
#define HitB Score(1, 15)
#define HitK Score(0, 0)

#define Rook7thEnd Score(100, 100)
#define Rook6thEnd Score(25, 25)
#define Queen7thEnd Score(10, 10)

#define RQCrampFile Score(0, 5)
#define RQCrampFileOpen Score(5, 15)

static const uint32 wBxray[16] =
    {
    xrayB0, xrayBmP, xrayBmN, xrayBmK, xrayBmB, xrayBmB, xrayBmR, xrayBmQ,
	xrayB0, xrayBoP, xrayBoN, xrayBoK, xrayBoB, xrayBoB, xrayBoR, xrayBoQ
    };
static const uint32 bBxray[16] =
    {
    xrayB0, xrayBoP, xrayBoN, xrayBoK, xrayBoB, xrayBoB, xrayBoR, xrayBoQ,
	xrayB0, xrayBmP, xrayBmN, xrayBmK, xrayBmB, xrayBmB, xrayBmR, xrayBmQ
    };
static const uint32 wRxray[16] =
    {
    xrayR0, xrayRmP, xrayRmN, xrayRmK, xrayRmB, xrayRmB, xrayRmR, xrayRmQ,
	xrayR0, xrayRoP, xrayRoN, xrayRoK, xrayRoB, xrayRoB, xrayRoR, xrayRoQ
    };
static const uint32 bRxray[16] =
    {
    xrayR0, xrayRoP, xrayRoN, xrayRoK, xrayRoB, xrayRoB, xrayRoR, xrayRoQ,
	xrayR0, xrayRmP, xrayRmN, xrayRmK, xrayRmB, xrayRmB, xrayRmR, xrayRmQ
    };
static const uint32 wQxrayD[16] =
    {
    xQ0d, xQmPd, xQmNd, xQmKd, xQmBd, xQmBd, xQmRd, xQmQd,
	xQ0d, xQoPd, xQoNd, xQoKd, xQoBd, xQoBd, xQoRd, xQoQd
    };
static const uint32 bQxrayD[16] =
    {
    xQ0d, xQoPd, xQoNd, xQoKd, xQoBd, xQoBd, xQoRd, xQoQd,
	xQ0d, xQmPd, xQmNd, xQmKd, xQmBd, xQmBd, xQmRd, xQmQd
    };
static const uint32 wQxrayO[16] =
    {
    xQ0hv, xQmPhv, xQmNhv, xQmKhv, xQmBhv, xQmBhv, xQmRhv, xQmQhv,
	xQ0hv, xQoPhv, xQoNhv, xQoKhv, xQoBhv, xQoBhv, xQoRhv, xQoQhv
    };
static const uint32 bQxrayO[16] =
    {
    xQ0hv, xQoPhv, xQoNhv, xQoKhv, xQoBhv, xQoBhv, xQoRhv, xQoQhv,
	xQ0hv, xQmPhv, xQmNhv, xQmKhv, xQmBhv, xQmBhv, xQmRhv, xQmQhv
    };
static const uint32 KingSafetyMult[16] =
	{
	0, 1, 4, 9, 16, 25, 36, 49,
	50, 50, 50, 50, 50, 50, 50, 50
	};
static const uint8 BishopTrapSq[64] =
    {
	0x00,  C2,  0x00, 0x00, 0x00, 0x00,  F2,  0x00,
	B3,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  G3,
	B4,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  G4,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	B5,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  G5,
	B6,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  G6,
	0x00,  C7,  0x00, 0x00, 0x00, 0x00,  F7,  0x00
	};
static const uint8 GoodBishopTrapSq[64] =
    {
	0x00,  D1,  0x00, 0x00, 0x00, 0x00,  E1,  0x00,
	C2,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  F2,
	C3,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  F3,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	C6,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  F6,
	C7,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  F7,
	0x00,  D8,  0x00, 0x00, 0x00, 0x00,  E8,  0x00
    };
static const uint64 RookTrapped[64] =
	{
	  0, Bitboard2 (A1, A2), Bitboard2 (A1, A2) | Bitboard2 (B1, B2), 0,
	  0, Bitboard2 (H1, H2) | Bitboard2 (G1, G2), Bitboard2 (H1, H2), 0,
	  0, 0, 0, 0, 0, 0, 0, 0,
	  0, 0, 0, 0, 0, 0, 0, 0,
	  0, 0, 0, 0, 0, 0, 0, 0,
	  0, 0, 0, 0, 0, 0, 0, 0,
	  0, 0, 0, 0, 0, 0, 0, 0,
	  0, 0, 0, 0, 0, 0, 0, 0,
	  0, Bitboard2 (A8, A7), Bitboard2 (A8, A7) | Bitboard2 (B8, B7), 0,
	  0, Bitboard2 (H8, H7) | Bitboard2 (G8, G7), Bitboard2 (H8, H7), 0
	};
static const uint64 CrampFile[8] =
	{
	FileB, 0, 0, 0, 0, 0, 0, FileG
	};
static const uint32 RankQueenEnd[8] =
	{
	0, 0, 0, Score(5, 5), Score(10, 10), Score(20, 20), Score(40, 40), 0
	};
static const uint32 PassedPawnMeClear[8] =
	{
	0, 0, 0, Score(0, 0), Score(0, 0), Score(3, 5), Score(5, 10), 0
	};
static const uint32 PassedPawnOppClear[8] =
	{
	0, 0, 0, Score(0, 0), Score(5, 10), Score(15, 30), Score(25, 50)
	};
static const uint32 PassedPawnCanMove[8] =
	{
	0, 0, 0, Score(1, 2), Score(2, 3), Score(3, 5), Score(5, 10), 0
	};
static const uint32 PassedPawnIsFree[8] =
	{
	0, 0, 0, Score(0, 0), Score(5, 10), Score(10, 20), Score(20, 40)
	};