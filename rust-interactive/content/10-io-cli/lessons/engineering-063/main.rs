mod fixture;
use std::fs::{self, File};
use std::io::{Read, Seek};

fn demo(root:&std::path::Path) -> std::io::Result<()> {
    fs::write(root.join("bytes.bin"), [b'A', 0xff, b'B'])?;
    let mut input = File::open(root.join("bytes.bin"))?;
    let mut text = String::from("saved:");
    let result = input.read_to_string(&mut text);
    println!("result={:?}", result.map_err(|error| error.kind()));
    println!("text={text:?} position={}", input.stream_position()?);

    let mut remaining = Vec::new();
    input.read_to_end(&mut remaining)?;
    println!("remaining={remaining:?}");
    Ok(())
}
fn main()->std::io::Result<()>{fixture::run(demo)}
