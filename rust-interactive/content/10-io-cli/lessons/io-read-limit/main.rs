use std::io::Read;
fn main()->std::io::Result<()>{
    for limit in [3,9]{
        let mut source:&[u8]=b"head23";
        let mut prefix=String::new();
        let unused={let mut limited=(&mut source).take(limit);limited.read_to_string(&mut prefix)?;limited.limit()};
        let mut tail=String::new();source.read_to_string(&mut tail)?;
        println!("prefix={prefix:?} unused={unused} tail={tail:?}");
    }
    Ok(())
}
