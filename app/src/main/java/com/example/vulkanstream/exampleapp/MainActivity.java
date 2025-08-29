package com.example.vulkanstream.exampleapp;

import androidx.annotation.NonNull;
import androidx.appcompat.app.AppCompatActivity;

import android.os.Bundle;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.widget.Button;
import android.widget.EditText;
import android.widget.Toast;

import com.example.vulkanstream.VulkanStreamLib;

public class MainActivity extends AppCompatActivity implements SurfaceHolder.Callback {

    private EditText ipAddressEditText;
    private EditText portEditText;
    private Button toggleServerButton;
    private SurfaceView surfaceView;

    private long serverPtr = 0;
    private boolean isServerRunning = false;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        ipAddressEditText = findViewById(R.id.ipAddressEditText);
        portEditText = findViewById(R.id.portEditText);
        toggleServerButton = findViewById(R.id.toggleServerButton);
        surfaceView = findViewById(R.id.surfaceView);

        // Initialize the native server and get a pointer to it.
        serverPtr = VulkanStreamLib.nativeInit();

        surfaceView.getHolder().addCallback(this);

        toggleServerButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                if (isServerRunning) {
                    stopServer();
                } else {
                    startServer();
                }
            }
        });
    }

    private void startServer() {
        if (serverPtr == 0) {
            Toast.makeText(this, "Native server not initialized.", Toast.LENGTH_SHORT).show();
            return;
        }

        String ipAddress = ipAddressEditText.getText().toString();
        String portStr = portEditText.getText().toString();

        if (ipAddress.isEmpty() || portStr.isEmpty()) {
            Toast.makeText(this, "IP address and port cannot be empty.", Toast.LENGTH_SHORT).show();
            return;
        }

        int port = Integer.parseInt(portStr);

        VulkanStreamLib.nativeStart(serverPtr, ipAddress, port);
        isServerRunning = true;
        toggleServerButton.setText("Stop Server");
        ipAddressEditText.setEnabled(false);
        portEditText.setEnabled(false);
        Toast.makeText(this, "Server started.", Toast.LENGTH_SHORT).show();
    }

    private void stopServer() {
        if (serverPtr != 0 && isServerRunning) {
            VulkanStreamLib.nativeStop(serverPtr);
            isServerRunning = false;
            toggleServerButton.setText("Start Server");
            ipAddressEditText.setEnabled(true);
            portEditText.setEnabled(true);
            Toast.makeText(this, "Server stopped.", Toast.LENGTH_SHORT).show();
        }
    }

    @Override
    protected void onDestroy() {
        // Ensure the server is stopped and destroyed to free native resources.
        if (serverPtr != 0) {
            VulkanStreamLib.nativeDestroy(serverPtr);
            serverPtr = 0;
        }
        super.onDestroy();
    }

    // SurfaceHolder.Callback methods

    @Override
    public void surfaceCreated(@NonNull SurfaceHolder holder) {
        // The surface is ready. Pass it to the native library.
        if (serverPtr != 0) {
            VulkanStreamLib.nativeSetSurface(holder.getSurface());
        }
    }

    @Override
    public void surfaceChanged(@NonNull SurfaceHolder holder, int format, int width, int height) {
        // Not used in this example.
    }

    @Override
    public void surfaceDestroyed(@NonNull SurfaceHolder holder) {
        // The surface is being destroyed. Inform the native library by passing null.
        if (serverPtr != 0) {
            VulkanStreamLib.nativeSetSurface(null);
        }
    }
}
