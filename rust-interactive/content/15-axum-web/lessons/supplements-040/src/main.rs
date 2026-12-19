use axum::{Router, body::Body, http::{Request, Response}};
use http_body_util::BodyExt;
use tower::ServiceExt;
async fn request(app: &Router, method: &str, path: &str, body: &str) -> Response<Body> {
    let request = Request::builder().method(method).uri(path).header("content-type", "application/json")
        .body(Body::from(body.to_owned())).unwrap();
    app.clone().oneshot(request).await.unwrap()
}
async fn successful_json(response: Response<Body>) -> serde_json::Value {
    assert_eq!(response.status().as_u16(),200,"成功查询必须返回200");
    json(response).await
}
async fn json(response: Response<Body>) -> serde_json::Value {
    let bytes = response.into_body().collect().await.unwrap().to_bytes();
    serde_json::from_slice(&bytes).unwrap()
}

async fn router_boundaries() {
    let app = lesson::app();
    let created = request(&app, "POST", "/tasks", r#"{"title":"keep"}"#).await;
    assert_eq!(created.status().as_u16(), 201);
    let before = json(created).await;
    let rejected = request(&app, "PATCH", "/tasks/1", r#"{"title":"","done":true}"#).await;
    assert_eq!(rejected.status().as_u16(), 400);
    assert_eq!(json(rejected).await["error"], "title required");
    let after = successful_json(request(&app, "GET", "/tasks/1", "").await).await;
    assert_eq!(after, before, "失败修改必须保留原状态");
    for (path, body, expected) in [("/tasks", "{", 400), ("/tasks", r#"{"title":2}"#, 422),
        ("/tasks", r#"{"title":" "}"#, 400), ("/missing", "{}", 404)] {
        assert_eq!(request(&app, "POST", path, body).await.status().as_u16(), expected);
    }
    let bad_media = Request::builder().method("POST").uri("/tasks").header("content-type", "text/plain")
        .body(Body::from(r#"{"title":"ok"}"#)).unwrap();
    assert_eq!(app.clone().oneshot(bad_media).await.unwrap().status().as_u16(), 415);
    assert_eq!(request(&app, "GET", "/tasks/nope", "").await.status().as_u16(), 400);
    assert_eq!(request(&app, "GET", "/tasks?limit=wrong", "").await.status().as_u16(), 400);
    assert_eq!(request(&app, "GET", "/tasks/999", "").await.status().as_u16(), 404);
    assert_eq!(request(&app, "PATCH", "/tasks/999", r#"{"title":"valid"}"#).await.status().as_u16(), 404);
    assert_eq!(request(&app, "DELETE", "/tasks/999", "").await.status().as_u16(), 404);
    assert_eq!(successful_json(request(&app, "GET", "/tasks", "").await).await, serde_json::json!([before]));
    println!("router_errors=400,422,415,404 state_preserved=true");
}
mod managed;
async fn real_http() -> Result<(),Box<dyn std::error::Error>> {
    let listener=tokio::net::TcpListener::bind("127.0.0.1:0").await?;
    let base=format!("http://{}",listener.local_addr()?);
    let(stop,signal)=tokio::sync::oneshot::channel();
    let server=tokio::spawn(async move{axum::serve(listener,lesson::app()).with_graceful_shutdown(async{let _=signal.await;}).await});
    let result:Result<_,reqwest::Error>=async{
        let client=reqwest::Client::builder().no_proxy().timeout(std::time::Duration::from_millis(500)).build()?;
        let response=client.post(format!("{base}/tasks")).json(&serde_json::json!({"title":"http"})).send().await?;
        let created_status=response.status().as_u16();let media=response.headers().get("content-type").and_then(|v|v.to_str().ok()).unwrap_or("<none>").to_owned();let before:serde_json::Value=response.json().await?;
        let path=format!("{base}/tasks/1");
        let rejected=client.patch(&path).json(&serde_json::json!({"title":"","done":true})).send().await?;let rejected_status=rejected.status().as_u16();let rejected_body:serde_json::Value=rejected.json().await?;
        let after_response=client.get(&path).send().await?;let after_status=after_response.status().as_u16();let after:serde_json::Value=after_response.json().await?;
        let changed_response=client.patch(&path).json(&serde_json::json!({"title":"updated","done":true})).send().await?;let changed_status=changed_response.status().as_u16();let task:lesson::Task=changed_response.json().await?;
        let read_response=client.get(&path).send().await?;let read_status=read_response.status().as_u16();let read:lesson::Task=read_response.json().await?;
        let deleted=client.delete(&path).send().await?;let deleted_status=deleted.status().as_u16();let deleted_body=deleted.bytes().await?;
        let missing=client.get(&path).send().await?;let missing_status=missing.status().as_u16();let missing_body:serde_json::Value=missing.json().await?;
        let rows_response=client.get(format!("{base}/tasks")).send().await?;let rows_status=rows_response.status().as_u16();let rows:Vec<lesson::Task>=rows_response.json().await?;
        Ok((created_status,media,before,rejected_status,rejected_body,after_status,after,changed_status,task,read_status,read,deleted_status,deleted_body,missing_status,missing_body,rows_status,rows))
    }.await;
    let cleanup=managed::finish(stop,server).await;
    let(created_status,media,before,rejected_status,rejected_body,after_status,after,changed_status,task,read_status,read,deleted_status,deleted_body,missing_status,missing_body,rows_status,rows)=result?;
    cleanup?;
    assert_eq!(created_status,201);assert_eq!(media,"application/json");assert_eq!(before,serde_json::json!({"id":1,"title":"http","done":false}));
    assert_eq!(rejected_status,400);assert_eq!(rejected_body["error"],"title required");assert_eq!(after_status,200);assert_eq!(after,before,"真实HTTP失败修改必须保留原状态");
    assert_eq!(changed_status,200);assert!(task.done);assert_eq!(task.title,"updated");assert_eq!(read_status,200);assert_eq!(read,task);
    assert_eq!(deleted_status,204);assert!(deleted_body.is_empty());assert_eq!(missing_status,404);assert_eq!(missing_body["error"],"task missing");assert_eq!(rows_status,200);assert!(rows.is_empty());
    println!("http_crud=201,200,204,404 state_preserved=true");println!("shutdown_joined=true");Ok(())
}
async fn serve_terminal() {
    let listener = tokio::net::TcpListener::bind("127.0.0.1:0").await.unwrap();
    let base = format!("http://{}", listener.local_addr().unwrap());
    println!("{base}（Ctrl-C 停止并等待已接纳请求结束）");
    axum::serve(listener, lesson::app()).with_graceful_shutdown(async {
        tokio::signal::ctrl_c().await.unwrap();
    }).await.unwrap();
    println!("服务已退出");
}
#[tokio::main(flavor = "current_thread")]
async fn main() {
    if std::env::args().any(|arg| arg == "--serve") { serve_terminal().await; return; }
    router_boundaries().await;
    real_http().await.unwrap();
}
