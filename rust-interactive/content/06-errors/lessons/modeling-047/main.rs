fn describe(code: u16) -> String {
    println!("convert error");
    format!("E{}", code)
}

fn main() {
    let success: Result<u32, u16> = Ok(9);
    let failure: Result<u32, u16> = Err(12);
    let first: Result<u32, String> = success.map_err(describe);
    let second: Result<u32, String> = failure.map_err(describe);
    println!("{:?} {:?}", first, second);
}
