use std::io::Read;
fn main()->std::io::Result<()>{
    let mut input:&[u8]=b"ABCDE";
    let mut head=[0;2];
    let count=input.read(&mut head)?;
    println!("count={count} head={:?}",&head[..count]);
    let empty=input.read(&mut [])?;
    println!("empty={empty} remaining={}",input.len());
    let mut tail=Vec::new();
    let count=input.read_to_end(&mut tail)?;
    println!("tail={tail:?} added={count}");
    Ok(())
}
