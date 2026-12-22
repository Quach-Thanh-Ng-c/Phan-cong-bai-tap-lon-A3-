from pathlib import Path
import sys, subprocess as sp
import csv
exe=Path(__file__).resolve().parents[1]/'GiaoHang_Nhom04.exe'
if len(sys.argv)>1: exe=Path(sys.argv[1]).resolve()
assert exe.is_file(), 'Can bien dich chuong trinh truoc.'
import tempfile
work=tempfile.TemporaryDirectory()
out=Path(work.name)
if len(sys.argv)>2:
    out=Path(sys.argv[2]).resolve()
out.mkdir(exist_ok=True)
def tao(ma='D01',loai=2,kg=2,dai=50,rong=20,cao=20,km=7):
    return [1,loai,ma,'Lan','0123456789','So 12','Nam','0987654321','So 19',kg,dai,rong,cao,km]
d1=tao()
d2=tao('D02',4,25,70,40,30,10)
pc=[3,'D01','SP01']
dg=[4,'D01',3]
ct=[5,2,'D01']
xong=d1+pc+dg
ship='--- THONG KE THU NHAP THEO SHIPPER ---'
dv='--- THONG KE DOANH THU THEO LOAI DICH VU ---'
def run(no,keys,checks,neg=()):
    here=out/('KT%02d'%no)
    here.mkdir(exist_ok=True)
    inp=('\n'.join(map(str,keys+[0]))+'\n')
    (here/'vao.txt').write_text(inp,encoding='ascii')
    with sp.Popen([str(exe)],cwd=here,stdout=sp.PIPE,stdin=sp.PIPE,stderr=sp.PIPE) as p:
        try:
            s,e=p.communicate(inp.encode(),timeout=4)
        except sp.TimeoutExpired:
            p.kill();raise
    assert not e and p.returncode==0
    s=s.decode('ascii').replace('\r','')
    (here/'ra.txt').write_text(s,encoding='ascii')
    assert 'Da luu du lieu CSV va thoat chuong trinh.' in s
    for c in checks: assert c in s,(no,c,s[-1150:])
    for c in neg: assert c not in s,(no,c)
    print(no,'OK',flush=True)
    return s
run(1,['abc'],['Nhap so nguyen hop le trong [0, 7]'])
run(2,[8],['Nhap so nguyen hop le trong [0, 7]'])
run(3,['   '],['Khong duoc de trong!'])
run(4,[],['Da luu du lieu CSV'])
run(5,d1[:9]+[0]+d1[9:],['Nhap so thuc hop le','Da tao D01'])
run(6,[2,1]+tao(loai=1,kg=0.01),['Cuoc tam tinh: 8000 VND'])
run(7,[2,2]+tao(loai=1),['Cuoc tam tinh: 47000 VND'])
run(8,tao(loai=1),['Cuoc tam tinh: 32000 VND'])
run(9,d1,['Da tao D01 (Don Nhanh) | Cuoc tam tinh: 53200 VND | Du kien: 9.8 gio.'])
run(10,tao(loai=3),['Cuoc tam tinh: 96820 VND'])
run(11,d2,['Cuoc tam tinh: 350000 VND'])
run(12,d1+[1,1,'D01'],["Ma don 'D01' da ton tai!"])
run(13,tao(kg=20,dai=60)+pc,['Da phan cong SP01'])
run(14,tao(kg=20.01)+pc,['KHONG THE nhan don D01'])
run(15,tao(dai=61)+pc,['KHONG THE nhan don D01'])
run(16,tao(loai=4,kg=1,dai=10)+pc,['KHONG THE nhan don D01'])
run(17,tao(loai=4,kg=500)+[3,'D01','SP03'],['Da phan cong SP03'])
run(18,tao(loai=4,kg=500.01)+[3,'D01','SP03'],['KHONG THE nhan don D01'])
run(19,d1+[4,'D01',2],['Don chua phan cong shipper'])
run(20,xong+[4,'D01',1]+ct,['DaGiao -> Moi!','Trang thai : DaGiao'])
run(21,d1+[4,'D01',4]+[5,3,4],['Cap nhat D01 -> Huy.','Huy       -'])
run(22,d1+pc+[2,1]+ct,['Trang thai : DangGiao','Cuoc phi   : 53200 VND'])
s=run(23,[2,3]+xong+ct+d2+[3,'D02','SP03',4,'D02',3,6,7],['Cong thu lao +34580 VND','Cong thu lao +245000 VND',ship,dv,'279580 VND','403200 VND'])
assert s.index(ship)<s.index(dv)
path=out/'KT23'
for f in ['donhang.csv','shipper.csv']:
    print((path/f).read_text())
(out/'DuLieuMau.txt').write_bytes((path/'vao.txt').read_bytes())
def test_eof(keys, expected):
    folder=out/('KT24_'+str(len(keys)))
    folder.mkdir(exist_ok=True)
    text=''.join(str(k)+chr(10) for k in keys)
    r=sp.run([str(exe)],cwd=folder,input=text.encode('ascii'),stdout=sp.PIPE,stderr=sp.PIPE,timeout=3)
    assert r.returncode==0 and r.stdout.count(b'Het du lieu nhap.')==1 and not r.stderr
    if expected:
        lines=(folder/'donhang.csv').read_text().splitlines()
        assert len(lines)==2 and lines[1].startswith('D01;')
    else:
        assert not (folder/'donhang.csv').exists()
    (folder/('ra'+str(len(keys))+'.txt')).write_bytes(r.stdout)
test_eof([],False)
test_eof(d1[:10],False)
test_eof(d1+[1,2,'D02'],True)
print('24 OK (EOF)')
def extra(label,a,b):
    s=run(label,a,b)
    return s
extra(25,sum([tao(ma='M%03d'%i,loai=1) for i in range(1,102)],[]),['Da tao M100','danh sach day'])
extra(26,xong+dg+[6],['DaGiao -> DaGiao!','34580 VND'])
print('26/26 OK')
assert 'CANH BAO' in (out/'KT18/ra.txt').read_text()
assert len((out/'KT25/donhang.csv').read_text().splitlines())==101
for n,keys,checks,neg in [
    (27,d1+pc+[3,'D01','SP02']+dg+ct,['DangGiao -> DangGiao','Shipper: SP01','34580 VND'],['Da phan cong SP02']),
    (28,d1+pc+[4,'D01',4]+dg+[6,7],['Huy -> DaGiao','TONG CONG'],['Cong thu lao']),
    (29,d1[:9]+['2kg','',-4]+d1[9:]+[5,1],['Nhap so thuc hop le','Khong duoc de trong','Da tao D01'],[]),
    (30,d1+[4,'D01',3]+ct,['Moi -> DaGiao','Trang thai : Moi'],['Cong thu lao']),
    (31,d1[:5]+['Ngo "A"; so 5']+d1[6:],['Da tao D01'],[]),
    (32,d1+[4,'D01',4]+pc+ct,['Huy -> DangGiao','Chua phan cong'],['Da phan cong SP01']),
    (33,d1+[3,'D01','SP99',4,'X',3,5,2,'X'],['Khong tim thay ma don hoac ma shipper','Khong tim thay don hang'],[]),
    (34,d1+[2,1,5,2,'D01'],['31600 VND'],[])
]:
    run(n,keys,checks,neg)
with (out/'KT31/donhang.csv').open(newline='') as f:
    rows=list(csv.reader(f,delimiter=';'))
    assert len(rows[1])==15 and rows[1][4]=='Ngo "A"; so 5'
print('8 extra checks OK')
work.cleanup()


