fn double(value: u32) -> u32 {
    println!("convert ok");
    value * 2
}

fn main() {
    let success: Result<u32, &str> = Ok(4);
    let failure: Result<u32, &str> = Err("bad");
    println!("{:?}", success.map(double));
    println!("{:?}", failure.map(double));
}
