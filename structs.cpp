// structs.cpp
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


struct cannon
{
	cannon *next;
	short i,j;
	string name;
	short a,b;
	char direction;
	
	cannon()
	{
		next=NULL;
		a=0;
		b=2;
		direction='R';
	}
	
	void put(cannon *&w)
	{
		level[w->i][w->j][0]='3';
		level[w->i][w->j][1]=w->name[1];
		level[w->i][w->j][2]=w->name[2];
	}
	
	void move(cannon *&w)
	{
		if(level[w->i][w->j][2]!='0')
		{
			if(w->a==w->b)
			{
				w->name[2]='2';
				m_i=w->i;
				m_j=w->j;
				ch_d=direction;
				
				switch(level[w->i][w->j][1])
				{
					case 'A': { _fire_bullet(); } break;
					case 'B': { beam()		  ; } break;
				}
				w->a=0;
			}
			else
			{
				w->a++;
				w->name[2]='1';
			}
			w->put(w);
		}
	}
} *wfc=NULL,*wbc=NULL,*new_cannon=NULL;

struct fire_cannon: public cannon
{
	fire_cannon()
	{
		name="3A1";
	}
};

struct beam_cannon: public cannon
{
	beam_cannon()
	{
		name="3B1";
	}
};

struct something
{
	something *next;
	short i,j;
	string name;
	
	something()
	{
		next=NULL;
	}
	
	void put(something *&w)
	{
		ch_c=w->name[1];
		
		if(w->name[0]=='2' || w->name[0]=='3')
		{
			if(level0[w->i][w->j]=="1A0")
			{
				level[w->i][w->j]=w->name;
			}
		}
		else
		{
			if(level0[w->i][w->j][0]=='1')
			{
				if(level0[w->i][w->j][1]<'K')
				{
					if((ch_c=='C' || ch_c=='F') && level0[w->i][w->j][1]>'E')
					{
						switch(level0[w->i][w->j][1])
						{
							case 'F': { level[w->i][w->j][0]='9'; } break;
							case 'G': { level[w->i][w->j][0]='A'; } break;
							case 'H': { level[w->i][w->j][0]='B'; } break;
							case 'I': { level[w->i][w->j][0]='C'; } break;
							case 'J': { level[w->i][w->j][0]='D'; } break;
						}
						level[w->i][w->j][1]=w->name[1];
						level[w->i][w->j][2]=w->name[2];
					}
					else
					{
						switch(level0[w->i][w->j][1])
						{
							case 'A': { level[w->i][w->j][0]='4'; } break;
							case 'B': { level[w->i][w->j][0]='5'; } break;
							case 'C': { level[w->i][w->j][0]='6'; } break;
							case 'D': { level[w->i][w->j][0]='7'; } break;
							case 'E': { level[w->i][w->j][0]='7'; } break;
						}
						level[w->i][w->j][1]=w->name[1];
						level[w->i][w->j][2]=w->name[2];
					}
					
				}
			}
			else if(level0[w->i][w->j]=="2A0")
			{
				level[w->i][w->j][0]='8';
				level[w->i][w->j][1]=w->name[1];
				level[w->i][w->j][2]=w->name[2];
			}
		}
	}
	
	virtual void move(something *&w)=0;
} *wcr=NULL,*wj=NULL,*wbl=NULL,*wfb=NULL,*wsl=NULL,*wsk=NULL,*wba=NULL,*wh,*new_something=NULL;

void move_of_foe(something *&w);
void explosion(something *&w);
void step(something *&w);

struct crystal: public something
{
	crystal()
	{
		name="2D1";
	}
	
	virtual void move(something *&w)
	{
		if(w->name[2]!='1')
		{
			w->name[2]++;
			
			if(w->name[2]>'2')
			{
				w->name[2]='7';
			}
		}
	}
};

struct jar: public something
{
	jar()
	{
		name="0A0";
	}
	
	virtual void move(something *&w) { }
};

struct block: public something
{
	block()
	{
		name="0B0";
	}
	
	virtual void move(something *&w) { }
};

struct fire_bullet: public something
{
	fire_bullet()
	{
		name="0Cn";
	}
	
	virtual void move(something *&w)
	{
		if(level[w->i][w->j][1]=='C' && level[w->i][w->j][2]==w->name[2])
		{
			level[w->i][w->j]=level0[w->i][w->j];
		}
		
		
		switch(w->name[2])
		{
			case 'U': { w->i--; if(w->i< 0) w->name[2]='0'; } break;
		    case 'D': { w->i++; if(w->i>15) w->name[2]='0'; } break;
		    case 'L': { w->j--; if(w->j< 0) w->name[2]='0'; } break;
		    case 'R': { w->j++; if(w->j>15) w->name[2]='0'; } break;
		}
		
		if(w->name[2]!='0')
		{
			m_i=w->i;
			m_j=w->j;
			attack_from_cannon();
			
			if(col==false)
			{
				w->put(w);
				level[w->i][w->j][2]+=32;
			}
			
		}
		else
		{
			col=true;
		}
		
		if(col)
		{
			attack(atk=6, w->i, w->j);
		}
	}
};

struct slime: public something
{
	slime()
	{
		name="0D2";
	}
	
	virtual void move(something *&w)
	{
		if(w->name[2]=='1')
		{
			move_of_foe(w);
			w->name[2]='2';
			w->put(w);
		}
		else
		{
			w->name[2]='1';
			w->put(w);
		}
	}
};

struct skeleton: public something
{
	skeleton()
	{
		name="0E0";
	}
	 
	virtual void move(something *&w)
	{
		move_of_foe(w);
	}
};

struct bat: public something
{
	bat()
	{
		name="0F0";
	}
	
	virtual void move(something *&w)
	{
		move_of_foe(w);
	}
};

struct hero: public something
{
	hero()
	{
		name="0G0";
	}
	
	void dp()
	{
		something *w=wbl;
		
		while(w)
		{
			if(m_i==w->i && m_j==w->j)
			{
				w->i=mi;
				w->j=mj;
				w->put(w);
			}
			w=w->next;
		}
		mh=true;
	}
	
	void att()
	{
		attack(atk=5, m_i, m_j);
		mh=true;
	}
	
	void dpcm()
	{
		if(level[mi][mj][0]=='1')
		{
			if(level[mi][mj][1]<'D')
			{
				dp();
			}
			else if(level[mi][mj][1]<'F')
			{
				other_field(mi,mj,"1K2");
				att();
			}
			else if(level[mi][mj][1]=='F')
			{
				other_field(mi,mj,"1C0");
				att();
			}
			else if(level[mi][mj][1]<'K')
			{
				att();
			}
		}
		else if(level[mi][mj][0]=='2' && level[mi][mj][1]=='A')
		{
			dp();
		}
		else
		{
			if(level[mi][mj][1]=='C')
			{
				collision_with_bullet(lod=true);
				
				if(col)
				{
					attack(atk=6, mi, mj);
				}
				dp();
			}
			else if(level[mi][mj][1]=='H')
			{
				if(level[mi][mj][0]<'9')
				{
					dp();
				}
				else 
				{
					if(level[mi][mj][0]=='9')
					{
						other_field(mi,mj,"1C0");
					}
					att();
				}
			}
		}
	}
	
	void displacement()
	{
		switch(ch_d)
		{
			case 'U': { if(m_i-1>-1) { mi=m_i-1; mj=m_j  ; dpcm(); } else { att(); } } break;
		    case 'D': { if(m_i+1<16) { mi=m_i+1; mj=m_j  ; dpcm(); } else { att(); } } break;
		    case 'L': { if(m_j-1>-1) { mi=m_i  ; mj=m_j-1; dpcm(); } else { att(); } } break;
		    case 'R': { if(m_j+1<16) { mi=m_i  ; mj=m_j+1; dpcm(); } else { att(); } } break;
		}
	}
	
	void direction(something *&w)
	{
		switch(ch_d)
		{
			case 'U': { if(w->i-1>-1) { m_i=w->i-1; m_j=w->j  ; } else { return; } } break;
		    case 'D': { if(w->i+1<16) { m_i=w->i+1; m_j=w->j  ; } else { return; } } break;
		    case 'L': { if(w->j-1>-1) { m_i=w->i  ; m_j=w->j-1; } else { return; } } break;
		    case 'R': { if(w->j+1<16) { m_i=w->i  ; m_j=w->j+1; } else { return; } } break;
		}
		
		if(level[m_i][m_j][0]<'4')
		{
			if(level[m_i][m_j][0]=='1')
			{
				if(level[m_i][m_j][1]<'F')
				{
					step(w);
					mh=true;
				}
			}
			else if(level[m_i][m_j][0]=='2')
			{
				if(level[m_i][m_j][1]=='A')
				{
					step(w);
					mh=true;
				}
				else if(level[m_i][m_j][1]=='B')
				{
					if(level[m_i][m_j][2]=='1')
					{
						other_field(m_i,m_j,"2B2");
					}
					else
					{
						other_field(m_i,m_j,"2B1");
					}
					mh=true;
				}
				else if(level[m_i][m_j][1]=='D')
				{
					attack_on_crystal(m_i, m_j);
					mh=true;
				}
			}
		}
		else if(level[m_i][m_j][0]<'9')
		{
		 	if(level[m_i][m_j][1]!='H')
		 	{
			 	switch(level[m_i][m_j][1])
				{
					case 'A': { atk=4; } break;
					case 'B':
					{
						displacement();
						
						if(mh)
						{
							step(w);
							mh=true;
						}
						return;
					}
					break;
					case 'C':
					{
						collision_with_bullet(lod=true);
						
						if(col)
						{
							if(god==false)
							{
								mhd=10;
								level[w->i][w->j]=level0[w->i][w->j];
							}
							else
							{
								step(w);
							}
							mh=true;
						}
						else
						{
							step(w);
							mh=true;
						}
						return;
					}
					break;
					case 'D': { atk=7; } break;
					case 'E': { atk=8; } break;
					case 'F': { atk=9; } break;
				}
				attack(atk, m_i, m_j);
				mh=true;
			}
			else
			{
				step(w);
				mh=true;
			}
		}
		else
		{
			if(level[m_i][m_j][1]=='F')
			{
				attack(atk=9, m_i, m_j);
				mh=true;
			}
		}
	}
	
	virtual void move(something *&w)
	{
		while(mh==false)
		{
			switch(getch())
			{
				case 'W':
			    case 'w':
			    case 'I':
			    case 'i':
			    case '8':
			    {
			    	ch_d='U';
			    	direction(w);
				}
				break;
				//
				case 'S':
			    case 's':
			    case 'K':
			    case 'k':
			    case '5':
			    {
			    	ch_d='D';
			    	direction(w);
				}
				break;
				//
				case 'A':
			    case 'a':
			    case 'J':
			    case 'j':
			    case '4':
			    {
			    	ch_d='L';
			    	direction(w);
				}
				break;
				//
				case 'D':
			    case 'd':
			    case 'L':
			    case 'l':
			    case '6':
			    {
			    	ch_d='R';
			    	direction(w);
				}
				break;
				//
				//
				//
			    case 'R':
			    case 'r':
			    {
			    	mhd=11;
					level[w->i][w->j]=level0[w->i][w->j];
					mh=true;
				}
				break;
				//
				case 'T':
				case 't':
			    {
			    	if(l<11)
			    	{
			    		mhd=21;
						level[w->i][w->j]=level0[w->i][w->j];
						mh=true;
					}
			    	
				}
				break;
				//
				case 'G':
				case 'g':
			    {
			    	if(l>0)
			    	{
			    		mhd=22;
						level[w->i][w->j]=level0[w->i][w->j];
						mh=true;
					}
			    	
				}
				break;
				//
				case 'B':
				case 'b':
			    {
					mh=true;
				}
				break;
				//
				case 'Y':
				case 'y':
			    {
			    	god=!god;
					show_level_and_informations();
				}
				break;
				//
				case '[':
			    {
			    	sl=!sl;
					show_level_and_informations();
				}
				break;
				//
				case ']':
			    {
			    	sloo=!sloo;
					show_level_and_informations();
				}
				break;
				//
				case '0':
			    {
			    	mhd=123;
					mh=true;
				}
			}
		}
		mh=false;
	}
};
