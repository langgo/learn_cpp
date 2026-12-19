use std::io::{BufRead,Cursor};
fn read_all(bytes: &[u8]) -> std::io::Result<Vec<String>> {
    let mut result = Vec::new();
    for line in Cursor::new(bytes).lines() { result.push(line?); }
    Ok(result)
}

fn main(){
    println!("{:?}",read_all(b"one\r\ntwo\n").unwrap());
    println!("bad={}",read_all(b"ok\n\xff\n").is_err());
}
