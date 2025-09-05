clear all;
Ts=1;
M=43;
p=43;
N=85;
a=0.5;
gamma=1;
n = 40*85;
Q=eye(p);

syms u1 u2 x1 x2
dx1=-0.0018*u2*x1^(9/8)+0.9*u1;
dx2=(0.073*u2-0.016)*x1^(9/8)-0.1*x2;
y2=x2;
A=jacobian([dx1;dx2],[x1,x2]);
B=jacobian([dx1 dx2],[u1 u2]);
A=subs(A,[u1 u2 x1 x2],[7.2346 18.6545 108 2609.608 ]);
B=subs(B,[u1 u2 x1 x2],[7.2346 18.6545 108 2609.608 ]);
A=double(A);
B=double(B);
C=[0 1];
linearsystem=ss(A,B,C,0);
linearsystem_z=c2d(linearsystem,Ts);
h=impulse(linearsystem_z);
H1=toeplitz(h(2:p+1,1,1),zeros(1,p));
H2=toeplitz(h(2:p+1,1,2),zeros(1,p));
H=[H1(:,1:M),H2(:,1:M)];
H1_=hankel(h(3:N+1,1,1),zeros(1,N-1));
H2_=hankel(h(3:N+1,1,2),zeros(1,N-1));
H_=[H1_(1:p,:),H2_(1:p,:)];
x = zeros(2,n);
y=zeros(n,1);
yd=zeros(n,1);
ym=zeros(n,1);
r=zeros(1,n);
t=400:n;
ts=sin(.1*t);

b=260;
pulser(1:4*85)=b;
pulser(8*85+1:16*85)=1.1*b;
pulser(16*85+1:24*85)=1.2*b;
pulser(24*85+1:32*85)=1.1*b;
pulser(32*85+1:40*85)=b;



r(1,400:40*85)=r(1,400:40*85)+pulser(400:40*85);
u=zeros(2,n);
R1=360.7114905^2*gamma*eye(M,M);
z1=zeros(M,M);
R2=90000*1.66317556^2*gamma*eye(M,M);
d=0;
R=[R1,z1 ; z1,R2];

x(1,N)=108;
x(2,N)=2609.608;
for t=N:n
    for i=1:p
        yd(t+i)=(a^i)*y(t)+(1-a^i)*r(1,t);
    end
    u_=[flip(u(1,t-N+1:t-1)),flip(u(2,t-N+1:t-1))]'; 
    E = yd(t+1:t+p) - H_*u_ - ones(p,1)*d;
    uc=(H'*Q*H+R)^(-1)*H'*Q*E;
    u(1,t)=uc(1);
    u(2,t)=uc(M+1);
    u1=uc(1)+7.2345;
    u2=uc(M+1)+18.6545;
    x(1,t+1)=Ts*(-0.0018*u2*x(1,t)^(9/8)+0.9*u1)+x(1,t);
    x(2,t+1)=Ts*((0.073*u2-0.016)*x(1,t)^(9/8)-0.1*x(2,t))+x(2,t);
    y(t+1)=x(2,t+1)-2609.608;
        ym = H*uc + H_*u_;
    d = y(t+1,1) - ym(1);
   end
plot(y(1:n)+2609);hold on;plot(r(1:n)+2609);
