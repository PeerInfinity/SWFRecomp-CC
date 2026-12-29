import sys; from PIL import Image
im=Image.open(sys.argv[1]).convert('L'); W,H=im.size; print(W,H); p=im.load()
cells=[('a_size20',0,0),('b_size32',100,0),('c_lines',200,0),('d_leading6',300,0),('e_right',0,100),('f_center',100,100),('g_margin',200,100),('h_mixed',300,100),('i_fontB',0,200),('j_autoleft',100,200),('k_autocenter',200,200),('l_autoright',300,200),('m_tag',0,300)]
for n,x0,y0 in cells:
    seen=set(); out=[]
    w=100; h=100 if n!='m_tag' else 120
    for y in range(y0,min(H,y0+h)):
        for x in range(x0,min(W,x0+w)):
            if (x,y) in seen or p[x,y]>=250: continue
            st=[(x,y)]; seen.add((x,y)); c=[]
            while st:
                a,b=st.pop(); c.append((a,b))
                for q in ((a+1,b),(a-1,b),(a,b+1),(a,b-1)):
                    if 0<=q[0]<W and 0<=q[1]<H and q not in seen and p[q]<250: seen.add(q); st.append(q)
            xs=[a for a,_ in c]; ys=[b for _,b in c]; mx=(min(xs)+max(xs))//2; my=(min(ys)+max(ys))//2
            cov=lambda a,b:(255-p[a,b])/255
            L=min(xs)+1-cov(min(xs),my); Rr=max(xs)+cov(max(xs),my); T=min(ys)+1-cov(mx,min(ys)); B=max(ys)+cov(mx,max(ys))
            out.append('x %.2f..%.2f y %.2f..%.2f'%(L-x0,Rr-x0,T-y0,B-y0))
    print(n,'|',' ; '.join(out))
