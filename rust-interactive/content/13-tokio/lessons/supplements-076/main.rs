use tokio::sync::watch;

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, mut rx) = watch::channel("ready");
    {
        let matched = rx.wait_for(|value| *value == "ready").await.unwrap();
        println!("matched_now={} has_changed={}", *matched, matched.has_changed());
    }
    println!("after_wait_has_changed={:?}", rx.has_changed());
    tx.send("next").unwrap();
    {
        let second = rx.wait_for(|value| *value == "next").await.unwrap();
        println!("second={} has_changed={}", *second, second.has_changed());
    }
    tx.send("latest").unwrap();
    println!("new_has_changed={:?}", rx.has_changed());

    let (tx2, mut rx2) = watch::channel(1);
    drop(tx2);
    let err = rx2.wait_for(|value| *value == 99).await.is_err();
    println!("closed_nonmatching_err={err}");

    let (tx3, mut rx3) = watch::channel(7);
    drop(tx3);
    let ok = rx3.wait_for(|value| *value == 7).await.is_ok();
    println!("closed_matching_ok={ok}");
}
