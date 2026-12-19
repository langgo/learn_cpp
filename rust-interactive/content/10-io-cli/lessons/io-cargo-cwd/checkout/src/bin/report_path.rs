fn main()->std::io::Result<()>{
    let path=if std::env::args().nth(1).as_deref()==Some("package"){
        std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("report.txt")
    }else{std::path::PathBuf::from("report.txt")};
    print!("{}",std::fs::read_to_string(path)?);Ok(())
}
