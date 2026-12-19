fn main() {
    let value = helper::value();
    let out = std::env::var("OUT_DIR").unwrap();
    let path = std::path::Path::new(&out).join("generated.rs");
    std::fs::write(path, format!("pub const VALUE: u32 = {value};\n")).unwrap();
}
