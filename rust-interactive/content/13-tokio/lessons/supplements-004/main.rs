#[tokio::main(flavor = "current_thread")]
async fn main() {
    let text = String::from("rust");
    let (length, first) = tokio::join!(
        async { text.len() },
        async { text.chars().next().unwrap() }
    );
    println!("length={length} first={first}");

}
