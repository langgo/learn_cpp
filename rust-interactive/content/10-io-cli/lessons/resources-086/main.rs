use std::io::{self, IoSlice, Write};

struct Collector(Vec<u8>);

impl Write for Collector {
    fn write(&mut self, buf: &[u8]) -> io::Result<usize> {
        self.0.extend_from_slice(buf);
        Ok(buf.len())
    }
    fn flush(&mut self) -> io::Result<()> {
        Ok(())
    }
}

fn main()->io::Result<()> {
    let mut c = Collector(Vec::new());
    let bufs = [IoSlice::new(b"ab"), IoSlice::new(b"cd"), IoSlice::new(b"ef")];
    let n = c.write_vectored(&bufs).unwrap();
    println!("write_vectored = {n}, got = {:?}", String::from_utf8_lossy(&c.0));

    let all_empty = [IoSlice::new(b""), IoSlice::new(b"")];
    let n0 = c.write_vectored(&all_empty).unwrap();
    println!("all_empty = {n0}");

    let mut c2 = Collector(Vec::new());
    let mut slices = [IoSlice::new(b"ab"), IoSlice::new(b"cd"), IoSlice::new(b"ef")];
    let mut left = &mut slices[..];
    let mut total = 0;
    while left.iter().any(|part|!part.is_empty()) {
        match c2.write_vectored(left){
            Ok(0)=>return Err(io::ErrorKind::WriteZero.into()),
            Ok(n)=>{total+=n;IoSlice::advance_slices(&mut left,n);}
            Err(e) if e.kind()==io::ErrorKind::Interrupted=>continue,
            Err(e)=>return Err(e),
        }
    }
    println!("loop total = {total}, got = {:?}, left = {}", String::from_utf8_lossy(&c2.0), left.len());
    Ok(())
}
