// creating_and_deleting_somethings.cpp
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

void put_cannon(cannon *&w)
{
	w->i=positions[l][kk][j]-65;
	w->j=positions[l][kk][j+1]-65;
	w->b=time_reload[l][kk][jj]-48;
	w->direction=direction_cannnons[l][kk][jj];
}

void _new_cannon(cannon *w)
{
	while (w->next)
	{
		w=w->next;
	}
	w->next=new_cannon;
	new_cannon->next=NULL;
	put_cannon(new_cannon);
}

void put(something *&w)
{
	w->i=positions[l][kk][j]-65;
	w->j=positions[l][kk][j+1]-65;
}

void _new_something(something *w)
{
	while (w->next)
	{
		w=w->next;
	}
	w->next=new_something;
	new_something->next=NULL;
	put(new_something);
}

void create()
{
	j=0;
	ii=0;
	kk=0;
	
	for(i=0; i<9; i++)
	{
		ii=amount_object[l][i]*2;
		j=0;
		
		switch(i)
		{
			case 0: { if(j<ii) { jj=0; for(j=0; j<ii; j+=2) { if(wfc==NULL) { wfc=new fire_cannon; put_cannon(wfc); } else { new_cannon=new fire_cannon; _new_cannon(wfc); } jj++; } kk++; } } break;
			case 1: { if(j<ii) { jj=0; for(j=0; j<ii; j+=2) { if(wbc==NULL) { wbc=new beam_cannon; put_cannon(wbc); } else { new_cannon=new beam_cannon; _new_cannon(wbc); } jj++; } kk++; } } break;
			
			case 2: { if(j<ii) { for(j=0; j<ii; j+=2) { if(wcr==NULL) { wcr=new		crystal; put(wcr); } else { new_something=new	  crystal; _new_something(wcr); } } kk++; } } break;
			case 3: { if(j<ii) { for(j=0; j<ii; j+=2) { if(wj ==NULL) { wj =new			jar; put(wj ); } else { new_something=new		  jar; _new_something(wj ); } } kk++; } } break;
			case 4: { if(j<ii) { for(j=0; j<ii; j+=2) { if(wbl==NULL) { wbl=new		  block; put(wbl); } else { new_something=new		block; _new_something(wbl); } } kk++; } } break;
			case 5: { if(j<ii) { for(j=0; j<ii; j+=2) { if(wfb==NULL) { wfb=new fire_bullet; put(wfb); } else { new_something=new fire_bullet; _new_something(wfb); } } kk++; } } break;
			case 6: { if(j<ii) { for(j=0; j<ii; j+=2) { if(wsl==NULL) { wsl=new		  slime; put(wsl); } else { new_something=new		slime; _new_something(wsl); } } kk++; } } break;
			case 7: { if(j<ii) { for(j=0; j<ii; j+=2) { if(wsk==NULL) { wsk=new	   skeleton; put(wsk); } else { new_something=new	 skeleton; _new_something(wsk); } } kk++; } } break;
			case 8: { if(j<ii) { for(j=0; j<ii; j+=2) { if(wba==NULL) { wba=new			bat; put(wba); } else { new_something=new		  bat; _new_something(wba); } } kk++; } } break;
		}
	}
}

void put_direction_of_fire_bullets()
{
	something *w=wfb;
	
	while(w)
	{
		level[w->i][w->j][2]=w->name[2];
		w=w->next;
	}
}

void delete_beam()
{
	for(i=0; i<16; i++)
	{
		for(j=0; j<16; j++)
		{
			if(level[i][j][0]>'3' && level[i][j][1]=='H')
			{
				if(level[i][j][2]=='0')
				{
					level[i][j][2]='o';
				}
				else
				{
					level[i][j]=level0[i][j];
				}
				
			}
		}
	}
}

void _fb(something *&w)
{
	w->i=m_i;
	w->j=m_j;
	w->name[2]=ch_d;
	w->put(w);
	level[m_i][m_j][2]+=32;
}

void _fire_bullet()
{
	switch(ch_d)
	{
		case 'U': { m_i--; } break;
		case 'D': { m_i++; } break;
		case 'L': { m_j--; } break;
		case 'R': { m_j++; } break;
	}
	attack_from_cannon();
	
	if(col==false)
	{
		if(wfb)
		{
			something *w=wfb;
			
			while(w->next)
			{
				w=w->next;
			}
			w->next=new fire_bullet;
			w=w->next;
			_fb(w);
		}
		else
		{
			wfb=new fire_bullet;
			_fb(wfb);
		}
	}
}

void bm()
{
	if(level0[m_i][m_j][0]=='1')
	{
		switch(level0[m_i][m_j][1])
		{
			case 'A': { level[m_i][m_j][0]='4'; } break;
			case 'B': { level[m_i][m_j][0]='5'; } break;
			case 'C': { level[m_i][m_j][0]='6'; } break;
			case 'D': { level[m_i][m_j][0]='7'; } break;
			case 'E': { level[m_i][m_j][0]='7'; } break;
			case 'F': { level[m_i][m_j][0]='9'; } break;
			case 'G': { level[m_i][m_j][0]='A'; } break;
			case 'H': { level[m_i][m_j][0]='B'; } break;
			case 'I': { level[m_i][m_j][0]='C'; } break;
			case 'J': { level[m_i][m_j][0]='D'; } break;
		}
		level[m_i][m_j][1]='H';
	}
	else if(level0[m_i][m_j]=="2A0")
	{
		level[m_i][m_j]="8H0";
	}
}

void beam()
{
	col=false;
	
	switch(ch_d)
	{
		case 'U': { m_i--; attack_from_cannon(); while(col==false && m_i>-1) { bm(); m_i--; attack_from_cannon(); } } break;
		case 'D': { m_i++; attack_from_cannon(); while(col==false && m_i<16) { bm(); m_i++; attack_from_cannon(); } } break;
		case 'L': { m_j--; attack_from_cannon(); while(col==false && m_j>-1) { bm(); m_j--; attack_from_cannon(); } } break;
		case 'R': { m_j++; attack_from_cannon(); while(col==false && m_j<16) { bm(); m_j++; attack_from_cannon(); } } break;
	}
	col=false;
}

void attack(short &a, short &a_i, short &a_j)
{
	if(a<3)
	{
		cannon *cn=NULL;
		
		switch(a)
		{
			case 1: { cn=wfc; } break;
			case 2: { cn=wbc; } break;
		}
		
		if(cn)
		{
			if(a_i==cn->i && a_j==cn->j)
			{
				level[a_i][a_j]=level0[a_i][a_j];
				
				if(cn->next)
				{
					cannon *cn2=cn->next;
					delete cn;
					
					switch(a)
					{
						case 1: { wfc=cn2; } break;
						case 2: { wbc=cn2; } break;
					}
				}
				else
				{
					delete cn;
					
					switch(a)
					{
						case 1: { wfc=NULL; } break;
						case 2: { wbc=NULL; } break;
					}
				}
			}
			else if(cn->next)
			{
				cannon *cn2=cn->next;
				
				while(cn2)
				{
					if(a_i==cn2->i && a_j==cn2->j)
					{
						level[a_i][a_j]=level0[a_i][a_j];
						
						if(cn2->next)
						{
							cn->next=cn2->next;
							delete cn2;
						}
						else
						{
							delete cn2;
							cn->next=NULL;
						}
						break;
					}
					cn=cn->next;
					cn2=cn2->next;
				}
			}
		}
	}
	else
	{
		something *st=NULL;
		
		switch(a)
		{
			case 3: { st=wcr; } break;
			case 4: { st=wj ; } break;
			case 5: { st=wbl; } break;
			case 6: { st=wfb; } break;
			case 7: { st=wsl; } break;
			case 8: { st=wsk; } break;
			case 9: { st=wba; } break;
		}
		
		if(st)
		{
			if(a_i==st->i && a_j==st->j)
			{
				if(a==6)
				{
					if(level[a_i][a_j][1]=='C' && (level[a_i][a_j][2]==st->name[2] || level[a_i][a_j][2]==st->name[2]+32))
					{
						level[a_i][a_j]=level0[a_i][a_j];
					}
				}
				else
				{
					level[a_i][a_j]=level0[a_i][a_j];
				}
				
				if(st->next)
				{
					something *st2=st->next;
					delete st;
					
					switch(a)
					{
						case 3: { wcr=st2; } break;
						case 4: { wj =st2; } break;
						case 5: { wbl=st2; } break;
						case 6: { wfb=st2; } break;
						case 7: { wsl=st2; } break;
						case 8: { wsk=st2; } break;
						case 9: { wba=st2; } break;
					}
				}
				else
				{
					delete st;
					
					switch(a)
					{
						case 3: { wcr=NULL; } break;
						case 4: { wj =NULL; } break;
						case 5: { wbl=NULL; } break;
						case 6: { wfb=NULL; } break;
						case 7: { wsl=NULL; } break;
						case 8: { wsk=NULL; } break;
						case 9: { wba=NULL; } break;
					}
				}
			}
			else if(st->next)
			{
				something *st2=st->next;
				
				while(st2)
				{
					if(a_i==st2->i && a_j==st2->j)
					{
						if(a==6)
						{
							if(level[a_i][a_j][1]=='C' && (level[a_i][a_j][2]==st2->name[2] || level[a_i][a_j][2]==st2->name[2]+32))
							{
								level[a_i][a_j]=level0[a_i][a_j];
							}
						}
						else
						{
							level[a_i][a_j]=level0[a_i][a_j];
						}
						
						if(st2->next)
						{
							st->next=st2->next;
							delete st2;
						}
						else
						{
							delete st2;
							st->next=NULL;
						}
						break;
					}
					st=st->next;
					st2=st2->next;
				}
			}
		}
	}
}

void reset()
{
	cannon *cn=NULL,*cn2=NULL;
	something *st=NULL,*st2=NULL;
	
	for(i=1; i<3; i++)
	{
		switch(i)
		{
			case 1: { cn=wfc; wfc=NULL; } break;
			case 2: { cn=wbc; wbc=NULL; } break;
		}
		
		if(cn)
		{
			if(cn->next)
			{
				cn2=cn->next;
				
				while(cn2)
				{
					delete cn;
					cn=cn2;
					cn2=cn->next;
				}
			}
			delete cn;
			cn=NULL;
		}
	}
	
	for(i=3; i<10; i++)
	{
		switch(i)
		{
			case 3: { st=wcr; wcr=NULL; } break;
			case 4: { st=wj ; wj =NULL; } break;
			case 5: { st=wbl; wbl=NULL; } break;
			case 6: { st=wfb; wfb=NULL; } break;
			case 7: { st=wsl; wsl=NULL; } break;
			case 8: { st=wsk; wsk=NULL; } break;
			case 9: { st=wba; wba=NULL; } break;
		}
		
		if(st)
		{
			if(st->next)
			{
				st2=st->next;
				
				while(st2)
				{
					delete st;
					st=st2;
					st2=st->next;
				}
			}
			delete st;
			st=NULL;
		}
	}
}
