use std::io::{self,ErrorKind,Write};
struct Sink { data:Vec<u8>, remaining:usize, interrupted:bool, chunks:Vec<usize> }
impl Write for Sink {
    fn write(&mut self,input:&[u8])->io::Result<usize>{
        if !self.interrupted{self.interrupted=true;return Err(ErrorKind::Interrupted.into());}
        let written=input.len().min(self.remaining).min(2);
        self.data.extend_from_slice(&input[..written]);self.remaining-=written;self.chunks.push(written);Ok(written)
    }
    fn flush(&mut self)->io::Result<()>{Ok(())}
}
fn main(){
    let mut sink=Sink{data:Vec::new(),remaining:4,interrupted:false,chunks:Vec::new()};
    let result=sink.write_all(b"abcd").map_err(|error|error.kind());
    println!("result={result:?} data={}",String::from_utf8_lossy(&sink.data));
    println!("writes={:?}",sink.chunks);
}
