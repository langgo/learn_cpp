use std::io::{self,Read};
struct FailingTail;

impl Read for FailingTail {
    fn read(&mut self, out: &mut [u8]) -> io::Result<usize> {
        if out.is_empty() {
            return Ok(0);
        }
        Err(io::Error::other("read stopped"))
    }
}

fn main(){
    let mut report = b"saved:".to_vec();
    let original_len = report.len();
    let mut stream = (&b"ab"[..]).chain(FailingTail);
    let result = stream.read_to_end(&mut report);
    println!( "failed={} partial={}", result.is_err(), String::from_utf8_lossy(&report));
    if result.is_err() {
        report.truncate(original_len);
    }
    println!( "restored={}", String::from_utf8_lossy(&report));
}
