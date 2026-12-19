async fn read(label: &str, value: Result<u8, &'static str>) -> Result<u8, &'static str> {
    println!("{label}");
    value
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let fast_failure = tokio::try_join!(biased;
        read("try primary", Err("offline")), read("try archive", Ok(7)),
    );
    println!("try={fast_failure:?}");
    let both = tokio::join!(biased;
        read("join primary", Err("offline")), read("join archive", Ok(7)),
    );
    println!("join={both:?}");
}
