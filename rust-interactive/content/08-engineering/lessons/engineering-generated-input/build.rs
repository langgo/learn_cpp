use std::{env, fs, io, path::PathBuf};

fn main() -> io::Result<()> {
    println!("cargo::rerun-if-changed=build.rs");
    println!("cargo::rerun-if-changed=src/price.txt");

    let text = fs::read_to_string("src/price.txt")?;
    let price: u32 = text.trim().parse().expect("price must be an integer");
    let out = PathBuf::from(env::var_os("OUT_DIR").expect("OUT_DIR"));
    fs::write(out.join("price.rs"), format!("const PRICE: u32 = {price};\n"))
}
