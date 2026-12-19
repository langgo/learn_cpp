fn main() {
    let local = String::from("owned");
    let permanent: &'static str = "fixed";
    println!("permanent={} local={}", permanent, local);
}
