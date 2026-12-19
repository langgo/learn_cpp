mod fixture;
use std::path::Path;
fn demo(root:&Path)->std::io::Result<()> {
    let missing = root.join("missing-child");
    let invalid = root.join("invalid\0path");
    println!("missing.exists={}", missing.exists());
    println!("missing.try_exists={:?}", missing.try_exists());
    println!("invalid.exists={}", invalid.exists());
    println!("invalid.error={}", invalid.try_exists().is_err());
    Ok(())
}
fn main()->std::io::Result<()>{fixture::run(demo)}
