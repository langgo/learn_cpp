fn main() {
    let owned = {
        let local = String::from("copied text");
        let view = local.as_str();
        view.to_owned()
    };
    println!("owned={}", owned);
}
