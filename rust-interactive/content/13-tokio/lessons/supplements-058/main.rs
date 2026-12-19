#[tokio::test]
async fn default_flavor() {
    let flavor = tokio::runtime::Handle::current().runtime_flavor();
    println!("default={flavor:?}");
    assert_eq!(flavor, tokio::runtime::RuntimeFlavor::CurrentThread);
}

#[tokio::test(flavor = "multi_thread", worker_threads = 2)]
async fn multi_flavor() {
    let flavor = tokio::runtime::Handle::current().runtime_flavor();
    println!("multi={flavor:?}");
    assert_eq!(flavor, tokio::runtime::RuntimeFlavor::MultiThread);
}

fn main() {}
