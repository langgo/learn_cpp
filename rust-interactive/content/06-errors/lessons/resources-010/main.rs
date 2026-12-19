fn main() {
    let owned: Result<String, String> = Ok(String::from("memo"));
    let view: Result<&str, &String> = owned.as_deref();
    println!("view={view:?}");
    println!("owned={owned:?}");
}
