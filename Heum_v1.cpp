// Heum_v1.cpp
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

#include "informations.cpp"
#include "show_level.cpp"
#include "help.cpp"

void attack_from_cannon();
void attack_on_crystal(short &a_i, short &a_j);
void _fire_bullet();
void beam();

void collision_with_bullet(bool &lack_of_dodge);

void attack(short &a, short &a_i, short &a_j);
void show_level_and_informations();

void other_field(short s_i, short s_j, string sf);

#include "structs.cpp"
#include "creating_and_deleting_somethings.cpp"
#include "action.cpp"
#include "end.cpp"

void step(something *&w)
{
	level[w->i][w->j]=level0[w->i][w->j];
	
	switch(ch_d)
	{
		case 'U': { w->i--; } break;
	    case 'D': { w->i++; } break;
	    case 'L': { w->j--; } break;
	    case 'R': { w->j++; } break;
	}
	w->put(w);
}

void collision_with_bullet(bool &lack_of_dodge)
{
	something *w=wfb;
	col=false;
	
	while(w)
	{
		if(w->i==m_i && w->j==m_j)
		{
			break;
		}
		w=w->next;
	}
	
	if(w==NULL)
	{
		return;
	}
	
	if(level[m_i][m_j][2]>'Z')
	{
		col=true;
	}
	else
	{
		switch(ch_d)
		{
			case 'U': { if(w->name[2]=='D') col=true; } break;
			case 'D': { if(w->name[2]=='U') col=true; } break;
			case 'L': { if(w->name[2]=='R') col=true; } break;
			case 'R': { if(w->name[2]=='L') col=true; } break;	
		}
	}
	
	if(col && lack_of_dodge)
	{
		attack(atk=6, m_i, m_j);
	}
}

void m_f(something *&w)
{
	switch(ch_d)
	{
	    case 'U': { if(w->i-1>-1) { m_i=w->i-1; m_j=w->j  ; } else { return; } } break;
		case 'D': { if(w->i+1<16) { m_i=w->i+1; m_j=w->j  ; } else { return; } } break;
	    case 'L': { if(w->j-1>-1) { m_i=w->i  ; m_j=w->j-1; } else { return; } } break;
	    case 'R': { if(w->j+1<16) { m_i=w->i  ; m_j=w->j+1; } else { return; } } break;
	}
	
	if(level[m_i][m_j][0]=='1')
	{
		if(ch_c=='F')
		{
			if(level[m_i][m_j][1]<'K')
			{
				step(w);
				mf=true;
			}
		}
		else
		{
			if(level[m_i][m_j][1]<'F')
			{
				step(w);
				mf=true;
			}
		}
	}
	else if(level[m_i][m_j][0]=='2')
	{
		if(level[m_i][m_j][1]=='A')
		{
			step(w);
			mf=true;
		}
	}
	else if(level[m_i][m_j][0]<'9')
	{
		if(level[m_i][m_j][1]!='H')
		{
			if(level[m_i][m_j][1]=='C')
			{
				collision_with_bullet(lod=false);
				
				if(col==false)
				{
					step(w);
					mf=true;
				}
			}
			else if(level[m_i][m_j][1]=='G')
			{
				if(god==false)
				{
					mhd=10;
					level[m_i][m_j]=level0[m_i][m_j];
				}
				mf=true;
			}
			else if(level[m_i][m_j][1]=='F' && ch_c!='F')
			{
				attack(atk=9, m_i, m_j);
				mf=true;
			}
		}
		else
		{
			step(w);
			mf=true;
		}
	}
	else
	{
		if(ch_c=='F')
		{
			if(level[m_i][m_j][1]=='C')
			{
				collision_with_bullet(lod=false);
				
				if(col==false)
				{
					step(w);
					mf=true;
				}
			}
		}
		else if(level[m_i][m_j][1]=='F')
		{
			attack(atk=9, m_i, m_j);
			mf=true;
		}
	}
}

void move_of_foe(something *&w)
{
	d_i=w->i-wh->i;
	d_j=w->j-wh->j;
	
	mf=false;
	
	if(d_i*d_i>d_j*d_j)
	{
		if(d_i<0) { directions[0]='D'; directions[3]='U'; } else { directions[0]='U'; directions[3]='D'; }
		if(d_j<0) { directions[1]='R'; directions[2]='L'; } else { directions[1]='L'; directions[2]='R'; }
	}
	else
	{
		if(d_j<0) { directions[0]='R'; directions[3]='L'; } else { directions[0]='L'; directions[3]='R'; }
		if(d_i<0) { directions[1]='D'; directions[2]='U'; } else { directions[1]='U'; directions[2]='D'; }
	}
	
	for(j=0; j<4; j++)
	{
		ch_d=directions[j];
		m_f(w);
		
		if(mf)
		{
			break;
		}
	}
}

void attack_on_crystal(short &a_i, short &a_j)
{
	something *w;
	w=wcr;
	
	while(w)
	{
		if(a_i==w->i && a_j==w->j )
		{
			w->name[2]++;
			break;
		}
		w=w->next;
	}
}

void attack_from_cannon()
{
	col=false;
	
	if(level[m_i][m_j][0]<'4')
	{
		if(level[m_i][m_j][0]=='1')
		{
			if(level[m_i][m_j][1]>'J')
			{
				col=true;
			}
		}
		else if(level[m_i][m_j][0]=='2')
		{
			if(level[m_i][m_j][1]=='D')
			{
				attack_on_crystal(m_i, m_j);
				col=true;
			}
			else if(level[m_i][m_j][1]!='A')
			{
				col=true;
			}
		}
		else if(level[m_i][m_j][0]=='3')
		{
			col=true;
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
					col=true;
					return;
				}
				break;
				case 'C':
				{
					collision_with_bullet(lod=true);
					return;
				}
				break;
				case 'D': { atk=7; } break;
				case 'E': { atk=8; } break;
				case 'F': { atk=9; } break;
				case 'G':
				{
					if(god==false)
					{
						mhd=10;
						level[m_i][m_j]=level0[m_i][m_j];
					}
					col=true;
					return;
				}
			}
			col=true;
			attack(atk, m_i, m_j);
		}
	}
	else
	{
		if(level[m_i][m_j][1]=='C')
		{
			collision_with_bullet(lod=true);
		}
		else if(level[m_i][m_j][1]=='F')
		{
			col=true;
			attack(atk=9, m_i, m_j);
		}
	}
}

void explosion(something *&w)
{
	for(i=0; i<4; i++)
	{
		m_i=w->i;
		m_j=w->j;
		
		switch(i)
		{
			case 0: { ch_d='U'; } break;
			case 1: { ch_d='D'; } break;
			case 2: { ch_d='L'; } break;
			case 3: { ch_d='R'; } break;
		}
		_fire_bullet();
	}
}

void explosions()
{
	something *w;
	
	do
	{
		mf=false;
		w=wcr;
		
		while(w)
		{
			if(w->name[2]>'6')
			{
				explosion(w);
				attack(atk=3, w->i, w->j);
				mf=true;
				break;
			}
			w=w->next;
		}
	}
	while(mf);
	
	w=wcr;
	
	while(w)
	{
		w->move(w);
		w->put(w);
		w=w->next;
	}
}

void move_of_objects()
{
	something *ws;
	cannon *wc;
	
	for(i=0; i<4; i++)
	{
		switch(i)
		{
			case 0: { ws=wsl; } break;
			case 1: { ws=wsk; } break;
			case 2: { ws=wba; } break;
			case 3: { ws=wfb; } break;
		}
		
		if(ws)
		{
			ch_c=ws->name[1];
		}
		
		while(ws)
		{
			ws->move(ws);
			ws=ws->next;
		}
	}
	explosions();
	action();
	
	for(i=0; i<2; i++)
	{
		switch(i)
		{
			case 0: { wc=wfc; } break;
			case 1: { wc=wbc; } break;
		}
		
		while(wc)
		{
			wc->move(wc);
			wc=wc->next;
		}
	}
	put_direction_of_fire_bullets();
	delete_beam();
}

void put_cannons()
{
	cannon *w;
	
	for(i=1; i<3; i++)
	{
		switch(i)
		{
			case 1: { w=wfc; } break;
			case 2: { w=wbc; } break;
		}
		
		while(w)
		{
			w->put(w);
			w=w->next;
		}
	}
}

void put_somethings()
{
	something *w;
	
	for(i=3; i<11; i++)
	{
		switch(i)
		{
			case 3:  { w=wcr; } break;
			case 4:  { w=wj ; } break;
			case 5:  { w=wbl; } break;
			case 6:  { w=wfb; } break;
			case 7:  { w=wsl; } break;
			case 8:  { w=wsk; } break;
			case 9:  { w=wba; } break;
			case 10: { w=wh ; } break;
		}
		
		while(w)
		{
			w->put(w);
			w=w->next;
		}
	}
}

void _show_level()
{
	cout<<endl;
	
	for(i=0; i<16; i++)
	{
		for(j=0; j<16; j++)
		{
			cout<<level[i][j]<<"|";
		}
		cout<<endl;
	}
}

void show_list_of_objects()
{
	something *ws;
	cannon *wc;
	
	cout<<endl;
	
	for(i=1; i<3; i++)
	{
		switch(i)
		{
			case 1: { cout<<"wfc"<<endl; wc=wfc; } break;
			case 2: { cout<<"wbc"<<endl; wc=wbc; } break;
		}
		
		while(wc)
		{
			cout<<wc->i<<":"<<wc->j<<" || ";
			wc=wc->next;
		}
		cout<<endl;
	}
	
	for(i=3; i<11; i++)
	{
		switch(i)
		{
			case  3: { cout<<"wcr"<<endl; ws=wcr; } break;
			case  4: { cout<<"wj" <<endl; ws=wj ; } break;
			case  5: { cout<<"wbl"<<endl; ws=wbl; } break;
			case  6: { cout<<"wfb"<<endl; ws=wfb; } break;
			case  7: { cout<<"wsl"<<endl; ws=wsl; } break;
			case  8: { cout<<"wsk"<<endl; ws=wsk; } break;
			case  9: { cout<<"wba"<<endl; ws=wba; } break;
			case 10: { cout<<"wh "<<endl; ws=wh ; } break;
		}
		
		while(ws)
		{
			cout<<ws->i<<":"<<ws->j<<" || ";
			ws=ws->next;
		}
		cout<<endl;
	}
}

void show_level_and_informations()
{
	show_level(level);
	
	if(god)
	{
		cout<<"\n GOD MODE";
	}
	if(l==11) 
	{
		cout<<"\n Ti End";
	}
	if(sl)
	{
		_show_level();
	}
	if(sloo)
	{
		show_list_of_objects();
	}
}

void playing()
{
	for(i=0; i<16; i++)
	{
		for(j=0; j<16; j++)
		{
			level0[i][j]=levels[l][i][j];
		}
	}
	
	for(i=0; i<16; i++)
	{
		for(j=0; j<16; j++)
		{
			level[i][j]=level0[i][j];
		}
	}
	e_i=points[l][0];
	e_j=points[l][1];
	wh->i=e_i;
	wh->j=e_j;
	x_i=points[l][2];
	x_j=points[l][3];
	
	s[0]=false;
	s[1]=false;
	s[2]=false;
	
	atk=0;
	mhd=0;
	create();
	put_cannons();
	put_somethings();
	show_level_and_informations();
	
	for(;;)
	{
		wh->move(wh);
		move_of_objects();
		
		if(end)
		{
			wh->i=x_i;
			wh->j=x_j;
			goto to_exit;
		}
		
		if(mhd)
		{
			reset();
			
			if(mhd==10)
			{
				show_level(level);
				cout<<"\n Death";
				
				if(sl)
				{
					_show_level();
				}
				if(sloo)
				{
					show_list_of_objects();
				}
				getch();
				l--;
				break;
			}
			else if(mhd==11)
			{
				l--;
				break;
			}
			else if(mhd==21 || mhd==123)
			{
				break;
			}
			else if(mhd==22)
			{
				l-=2;
				break;
			}
		}
		show_level_and_informations();
		
		to_exit:
		
		if(wh->i==x_i && wh->j==x_j)
		{
			reset();
			break;
		}
	}
}

void play()
{
	god=false;
	end=false;
	system("cls");
	cout<<"level? (1-10)\n";
	
	for(;;)
	{
		cin>>i;
		
		if(cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<streamsize>::max(),'\n');
			cout<<"Wrong input.\n";
			continue;
		}
		cin.ignore(std::numeric_limits<streamsize>::max(),'\n');
		
		if(i<1 || i>10)
		{
			cout<<"Wrong number.\n";
		}
		else
		{
			i--;
			break;
		}
	}
	
	for(l=i; l<12; l++)
	{
		if(end)
		{
			light();
			l=10;
			end=false;
		}
		playing();
		
		if(mhd==123)
		{
			return;
		}
	}
}

void about_game()
{
	system("chcp 1250 > nul");
	system("cls");
	
	cout<<"Title of game:";
	cout<<"\n";
	cout<<"\n- Heum v1";
	cout<<"\n";
	cout<<"\nAuthor:";
	cout<<"\n";
	cout<<"\n- Daniel Za³oga";
	cout<<"\n";
	cout<<"\nProgram:";
	cout<<"\n";
	cout<<"\n- Dev-C++ v5.11";
	cout<<"\n";
	cout<<"\nWebsite:";
	cout<<"\n";
	cout<<"\nhttps://github.com/Daniel-Zaloga5264";
	cout<<"\n";
	cout<<"\nLicense:";
	cout<<"\n";
	cout<<"\nGNU GENERAL PUBLIC LICENSE";
	cout<<"\nVersion 3, 29 June 2007";
	cout<<"\n";
	cout<<"\nCopyright (C) 2020-2021, 2026 Daniel Za³oga";
	cout<<"\n";
	cout<<"\n1. To menu";
	
	for(;;)
	{
		switch(getch())
	    {
	    	case '1':
			system("chcp 852 > nul");
		    	return;
	    }
	}
}

int main()
{	
	wh=new hero;
	
	for(;;)
	{
		system("cls");
		cout<<"1. Play\n2. Help\n3. About game\n4. Exit";
		
		to_switch:
		
		switch(getch())
	    {
		    case '1':
		        play();
		        break;
		    case '2':
		        help();
		        break;
		    case '3':
		        about_game();
		        break;
		    case '4':
		        exit(0);
		    default:
		    	goto to_switch;
	    }
	}
}
