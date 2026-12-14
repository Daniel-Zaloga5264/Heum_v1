// action.cpp
//
// This file is part of: Heum v1
//     https://github.com/Daniel-Zaloga5264
//
// Copyright (C) 2020-2021, 2026 Daniel Za³oga
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

void number_of_something(short &s_i, short &s_j)
{
	switch(level[s_i][s_j][1])
	{
		case 'A': { atk= 4;} break;
		case 'B': { atk= 5;} break;
		case 'C': { atk= 6;} break;
		case 'D': { atk= 7;} break;
		case 'E': { atk= 8;} break;
		case 'F': { atk= 9;} break;
		case 'G': { atk=10;} break;
	}
}

void other_field(short s_i, short s_j, string sf)
{
	level0[s_i][s_j]=sf;
	level[s_i][s_j]=sf;
}

void smashing_or_falling(short s_i, short s_j, string sf, bool b_falling)
{
	if(level[s_i][s_j][0]>'3' && level[s_i][s_j][1]!='H')
	{
		number_of_something(s_i, s_j);
		other_field(s_i, s_j, sf);
		
		if(b_falling && (atk==6 || atk==9))
		{
			something *w=NULL;
			
			switch(atk)
			{
				case 6: { w=wfb; } break;
				case 9: { w=wba; } break;
			}
			
			while(w)
			{
				if(s_i==w->i && s_j==w->j)
				{
					w->put(w);
					break;
				}
				w=w->next;
			}
		}
		else if(atk!=10)
		{
			attack(atk, s_i, s_j);
			
		}
		else if(god==false)
		{
			mhd=10;
		}
	}
	else
	{
		other_field(s_i, s_j, sf);
	}
}

void off_cannon(short c_i, short c_j)
{
	if(level[c_i][c_j][0]=='3')
	{
		cannon *w=NULL;
		
		switch(level[c_i][c_j][1])
		{
			case 'A': { w=wfc; } break;
			case 'B': { w=wbc; } break;
		}
		
		while(w)
		{
			if(c_i==w->i && c_j==w->j)
			{
				w->name[2]='0';
				w->put(w);
				break;
			}
			w=w->next;
		}
	}
}

void action()
{
	switch(l)
	{
		case 0:
		{
			if(level[10][14]=="2B2" && level0[8][14]!="1A0")
			{
				other_field(8,14,"1A0");
			}
			else if(level[10][14]=="2B1" && level0[8][14]!="2C0")
			{
				smashing_or_falling(8,14,"2C0",false);
			}
			
			if(level[1][9]!="2A0" && level0[1][13]!="1A0")
			{
				other_field(1,13,"1A0");
			}
			else if(level[1][9]=="2A0" && level0[1][13]!="2C0")
			{
				smashing_or_falling(1,13,"2C0",false);
			}
		}
		break;
		case 1:
		{
			if(s[0]==false)
			{
				if(level[14][2]!="2A0")
				{
					other_field(13,8,"1B0");
					s[0]=true;
				}
			}
			
			if(level[6][12]=="2B2" && level0[6][10]!="1B0")
			{
				i=6;
				
				for(j=10; j>5; j--)
				{
					other_field(i,j,"1B0");
				}
			}
			else if(level[6][12]=="2B1" && level0[6][10]!="1H0")
			{
				i=6;
				
				for(j=10; j>5; j--)
				{
					smashing_or_falling(i,j,"1H0",true);
				}
			}
			
			if(s[1]==false)
			{
				if(level[2][3][0]!='2' && level[2][9][0]!='2')
				{
					other_field(1,12,"1A0");
					other_field(2,12,"1A0");
					s[1]=true;
				}
			}
		}
		break;
		case 2:
		{
			if(level[14][14]=="2B2" && level0[13][13]!="1A0")
			{
				other_field(13,13,"1A0");
			}
			else if(level[14][14]=="2B1" && level0[13][13]!="2C0")
			{
				smashing_or_falling(13,13,"2C0",false);
			}
			
			if(s[0]==false)
			{
				if(level[10][4][0]!='2' && level[10][11][0]!='2')
				{
					other_field(8,3,"1A0");
					other_field(8,4,"1A0");
					other_field(8,5,"1A0");
					s[0]=true;
				}
			}
			
			if(s[1]==false)
			{
				if(level[5][4][0]!='2')
				{
					other_field(5,8,"1A0");
					other_field(6,8,"1A0");
					other_field(7,8,"1A0");
					s[1]=true;
				}
			}
			
			if(s[2]==false)
			{
				if(level[5][11][0]!='2')
				{
					other_field(3,13,"1A0");
					other_field(3,14,"1A0");
					s[2]=true;
				}
			}
		}
		break;
		case 3:
		{
			if(level[6][1]=="2B2" && level0[10][12]!="1A0")
			{
				other_field( 9, 9,"1A0");
				other_field( 9,10,"1A0");
				other_field(10,12,"1A0");
				other_field(11, 4,"1A0");
				other_field(11, 5,"1A0");
				other_field(11, 9,"1A0");
				other_field(11,10,"1A0");
			}
			else if(level[6][1]=="2B1" && level0[10][12]!="2C0")
			{
				smashing_or_falling( 9, 9,"2C0",false);
				smashing_or_falling( 9,10,"2C0",false);
				smashing_or_falling(10,12,"2C0",false);
				smashing_or_falling(11, 4,"2C0",false);
				smashing_or_falling(11, 5,"2C0",false);
				smashing_or_falling(11, 9,"2C0",false);
				smashing_or_falling(11,10,"2C0",false);
			}
		}
		break;
		case 4:
		{
			
		}
		break;
		case 5:
		{
			if(s[0]==false)
			{
				if(level[7][7][0]!='2' && level[8][7][0]!='2')
				{
					for(i=7; i<9; i++)
					{
						for(j=5; j>2; j--)
						{
							smashing_or_falling(i,j,"1J0",true);
						}
					}
					s[0]=true;
				}
			}
			
			if(s[1]==false)
			{
				if(level[7][8][0]!='2' && level[8][8][0]!='2')
				{
					for(i=7; i<9; i++)
					{
						for(j=10; j<13; j++)
						{
							smashing_or_falling(i,j,"1J0",true);
						}
					}
					s[1]=true;
				}
			}
		}
		break;
		case 6:
		{
			if(s[0]==false)
			{
				if(level[4][4][0]!='2')
				{
					i=4;
				
					for(j=6; j<10; j++)
					{
						smashing_or_falling(i,j,"1J0",true);
					}
					s[0]=true;
				}
			}
			
			if(s[1]==false)
			{
				if(level[4][11][0]!='2')
				{
					j=11;
				
					for(i=6; i<10; i++)
					{
						smashing_or_falling(i,j,"1J0",true);
					}
					s[1]=true;
				}
			}
			
			if(s[2]==false)
			{
				if(level[11][11][0]!='2')
				{
					smashing_or_falling(11,9,"1J0",true);
					smashing_or_falling(11,8,"1J0",true);
					s[2]=true;
				}
			}
			
			if(level[14][15]=="2B2" && level0[15][14]!="1E0")
			{
				other_field(15,14,"1E0");
			}
			else if(level[14][15]=="2B1" && level0[15][14]!="2C0")
			{
				smashing_or_falling(15,14,"2C0",false);
			}
		}
		break;
		case 7:
		{
			if(s[0]==false)
			{
				if(level[4][2][0]!='2')
				{
					off_cannon(3,3);
					off_cannon(5,3);
					s[0]=true;
				}
			}
			
			if(level[7][0]=="2B2" && level[8][0]=="2B2" && level0[7][3]!="1A0")
			{
				other_field(7,3,"1A0");
				other_field(8,3,"1A0");
			}
			else if((level[7][0]=="2B1" || level[8][0]=="2B1") && level0[7][3]!="1M0")
			{
				smashing_or_falling(7,3,"1M0",false);
				smashing_or_falling(8,3,"1M0",false);
			}
			
			if(s[1]==false)
			{
				if(level[11][2][0]!='2')
				{
					off_cannon(10,3);
					off_cannon(12,3);
					s[1]=true;
				}
			}
		}
		break;
		case 8:
		{
			
		}
		break;
		case 9:
		{
			if(level[1][9]=="2B2" && level[14][9]=="2B2" && level0[2][10]!="1A0")
			{
				other_field( 2,10,"1A0");
				other_field( 3,10,"1A0");
				other_field(12,10,"1A0");
				other_field(13,10,"1A0");
			}
			else if((level[1][9]=="2B1" || level[14][9]=="2B1") && level0[2][10]!="1M0")
			{
				smashing_or_falling( 2,10,"1M0",false);
				smashing_or_falling( 3,10,"1M0",false);
				smashing_or_falling(12,10,"1M0",false);
				smashing_or_falling(13,10,"1M0",false);
			}
			
			if(level[7][15]=="2B2" && level[8][15]=="2B2" && level0[7][10]!="1A0")
			{
				other_field(7,10,"1A0");
				other_field(8,10,"1A0");
			}
			else if((level[7][15]=="2B1" || level[8][15]=="2B1") && level0[7][10]!="1M0")
			{
				smashing_or_falling(7,10,"1M0",false);
				smashing_or_falling(8,10,"1M0",false);
			}
			
			if(s[0]==false)
			{
				if(level[7][9][2]!='1' || level[8][9][2]!='1')
				{
					s[0]=true;
				}
			}
			else
			{
				end=true;
			}
		}
	}
}
