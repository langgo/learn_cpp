fn main() {
    let path = r"C:\new\file";
    let quoted = r#"say "hello""#;
    println!("{path}");
    println!("{quoted}");
    let conventional = "C:\\cache\\new, label=\"A\"";
    println!("{conventional}");
}
