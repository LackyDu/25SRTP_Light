#include "PID.h"

void PID_Update(PID_t *p)
{
	p->Error1 = p->Error0;
	p->Error0 = p->Target - p->Actual;
	
	if (p->Ki > 1e-6)
	{
		p->ErrorInt += p->Error0;
		if(p->ErrorInt > 250.0 / p->Ki)
	  {
	  	p->ErrorInt = 250.0 / p->Ki;
	  }
		if(p->ErrorInt < -250.0 / p->Ki)
		{
			p->ErrorInt = -250.0 / p->Ki;
		}
	}
	else
	{
		p->ErrorInt = 0;
	}
	
	p->Out = p->Kp * p->Error0
		   + p->Ki * p->ErrorInt
		   + p->Kd * (p->Error0 - p->Error1);
	
	if (p->Out > p->OutMax) {p->Out = p->OutMax;}
	if (p->Out < p->OutMin) {p->Out = p->OutMin;}
}
