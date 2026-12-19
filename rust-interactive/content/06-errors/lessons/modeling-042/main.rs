fn show(result: Result<String, String>) {
    match result {
        Ok(value) => println!("value {}", value),
        Err(problem) => println!("error {}", problem),
    }
}

fn main() {
    show(Ok(String::from("saved")));
    show(Err(String::from("full")));
}
